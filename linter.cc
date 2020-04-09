// MIT License
//
// Copyright (c) 2018-2019 Brian Hays, Connor McMillin
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "linter.hpp"

/* C++ System */
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <experimental/filesystem>
#include <fstream>
#include <functional>
#include <optional>
#include <regex>
#include <string>
#include <variant>
#include <vector>

/* Third Party */
#include <tclap/CmdLine.h>

/* C System */
#include <fcntl.h>
#include <unistd.h>
#include <wait.h>

/* Project */
#include "error.hpp"
#include "nodes.hpp"

namespace fs = std::experimental::filesystem;

enum class FileType {
  C_SOURCE,
  C_HEADER,
};

/* Global Variables */
fs::path file_to_check;
FileType linted_file_type;
std::vector<Error> error_list;
std::vector<Include> include_list;
std::vector<Define> define_list;
std::vector<Statement> statement_list;
std::vector<std::string> variable_list;
std::vector<std::string> comment_list;
TranslationUnit * tu;
std::set<std::string> defined_types = {"tls_socket", "tls_acceptor", "tcp_socket", "tcp_acceptor", "traversal_func_t"};

/* CLI Args */
TCLAP::CmdLine cmd("Eastwood, a C lint tool", ' ', "alpha.0.7");
TCLAP::SwitchArg debug_switch(
    "d", "debug", "Print flex/bison debug information", cmd, false);
TCLAP::SwitchArg variable_switch(
    "v", "variables", "Print all variables", cmd, false);
TCLAP::SwitchArg function_length(
    "l", "function_length",
    "Warn for functions that exceed max function length", cmd, false);
TCLAP::SwitchArg function_header(
    "c", "function_header",
    "Print function header for each function "
    "(will not print if Rule 7 already fails)", cmd, false);
TCLAP::SwitchArg same_line_comment(
    "s", "same_line_comment", "Warn for comments that are beside code",
    cmd, false);
TCLAP::SwitchArg print_comments(
    "p", "print_comments", "Printf comments which aren't function headers or "
    "footers (unless there were malformed function headers or footers in which "
    "case those are printed as well)", cmd, false);
TCLAP::SwitchArg dump_code(
    "", "dump", "Dump the code from the AST", cmd, false);
TCLAP::SwitchArg dump_types(
    "", "types", "Dump the types from the parser's first pass", cmd, false);
TCLAP::SwitchArg dump_score(
    "", "score",
    "Print the score deduction calculated from the number of unique errors",
    cmd, false);
TCLAP::SwitchArg all(
    "a", "all", "Enable all command line arguments", cmd, false);
TCLAP::SwitchArg sort_by_error(
    "", "by-error", "Sort the results by error type", cmd, false);
TCLAP::MultiArg<std::string> include_paths(
    "I", "", "Include path for header resolution", false, "string");
TCLAP::UnlabeledMultiArg<std::string> file_args(
    "files", "The names of all files to be linted", true, "files to lint",
    false);

std::vector<Error> check_variable(Declarator * decl) {
  std::regex local_regex{R"([a-z][a-z0-9_]*)"};
  std::smatch results;
  if (std::regex_match(decl->name, results, local_regex)) {
    return {};
  } else {
    return {{Rule::R_1_A,
      "Variable \"" + decl->name + "\": Doesn't match the required format",
      decl->line - 1}};
  }
}

std::vector<Error> check_local_variable(Declarator * decl) {
  std::vector<Error> errors;

  std::vector<Error> variable_errors = check_variable(decl);
  errors.insert(errors.end(), variable_errors.begin(), variable_errors.end());

  return errors;
}

std::vector<Error> check_global_variable(Declarator * decl) {
  std::vector<Error> errors;

  std::regex global_regex{R"(g_.*)"};
  std::smatch results;
  if (!std::regex_match(decl->name, results, global_regex)) {
    errors.emplace_back(Rule::R_1_D,
        "Global variable \"" + decl->name + "\": Doesn't match the required format",
        decl->line - 1);
  }

  std::vector<Error> variable_errors = check_variable(decl);
  errors.insert(errors.end(), variable_errors.begin(), variable_errors.end());

  return errors;
}

void check_internal_spacing(NonCode * indent, std::uint64_t line) {
  if (!indent->single_space() && ((indent->non_code_list.size() == 0) ||
                (indent->non_code_list[0] != NonCode::Type::NEWLINE))) {
    error_list.emplace_back(Rule::R_3_C,
      "Space required after internal commas", line);
  }
}

void check_operation_spacing(NonCode * indent, std::uint64_t line) {
  if (!indent->single_space() && !indent->line_wrap()) {
    error_list.emplace_back(Rule::R_3_B,
      "Space required around operators", line);
  }
}

void check_unary_data_ref_spacing(NonCode * nc, std::uint64_t line) {
  if (!nc->empty() && !nc->line_wrap()) {
    error_list.emplace_back(Rule::R_3_B,
      "No space required around unary and reference operators",
      line);
  }
}

void check_function_spacing(NonCode * nc, std::uint64_t line) {
  if (!nc->empty()) {
    error_list.emplace_back(Rule::R_3_F,
      "Cannot put space between function name and parentheses preceding "
      "argument list.", line);
  }
}


void check_control_flow_spacing(NonCode * indent, std::uint64_t line) {
  if (!indent->single_space()) {
    error_list.emplace_back(Rule::R_3_A,
      "Space required between structure control and flow commands", line);
  }
}

void check_space_arithmetic(NonCode * left, NonCode * right,
  std::uint64_t line) {
  check_operation_spacing(left, line);
  check_operation_spacing(right, line);
  delete left;
  delete right;
}

bool is_paren_or_primary_or_neg(Expression * expr) {
  if (dynamic_cast<PostfixExpressions *>(expr)) {
    return true;
  }
  auto unary = dynamic_cast<UnaryOpExpr *>(expr);
  if (unary == NULL) {
    return false;
  } else {
    return is_paren_or_primary_or_neg(unary->expr);
  }
}

void check_headers(void) {
  std::string impl_header = file_to_check.stem().string() + ".h";

  /*
   * Check that the header being implemented is the first 
   * file included if it exists
   */
  if (linted_file_type == FileType::C_SOURCE) {
    auto it = std::find_if(include_list.begin(), include_list.end(),
      [&](auto& x) {return x.file == impl_header;});

    if (it != include_list.begin() && it != include_list.end()) {
      error_list.emplace_back(Rule::R_8_E,
        "The header being implemented must be listed first", it->line);
    } else if (it == include_list.end()) {
      error_list.emplace_back(Rule::R_8_A,
        "Missing header file for current source file");
    }

    // TODO(connor) *it->non_code should have two consecutive newlines
  }

  // Check that all files included using quotes exist locally
  for (auto& incl : include_list) {
    if (incl.local) {
      if (!fs::exists(incl.file)) {

        /* 
         * Check for local include in all include directories if not
         * in the current directory
         */
        bool found = false;
        for (auto &include_dir : include_paths.getValue()) {
          for (auto &f : fs::recursive_directory_iterator(include_dir)) {
            if (f.path().filename() == incl.file.filename()) {
              found = true;
              goto end_check;
            }
          }
        }

        end_check:
        if (found) {
          continue;
        }

        if (incl.file == fs::path(impl_header)) {
          error_list.emplace_back(Rule::R_8_A,
            "The .c file you are implementing should have an associated "
            ".h file", incl.line);
        } else {
          error_list.emplace_back(Rule::R_8_G,
            "Locally included file not found in the project directory",
            incl.line);
        }
      }
    }
  }

  // Check that there are no unix directory shortcuts (./ and ../)
  // in the include (if there is a ../ then there is a ./ so only check ./
  for (auto& incl : include_list) {
    if (incl.file.native().find("./") != std::string::npos) {
      error_list.emplace_back(Rule::R_8_D,
        "There should be no unix path shortcuts in include statements.",
        incl.line);
    }
  }

  // Check that the file are included in the proper order
  // file being implemented
  //
  // non-local includes
  //
  // local includes
  auto it = include_list.begin();
  if (it != include_list.end() && it->file == impl_header) {
    it++;
  }

  for (; it != include_list.end(); it++) {
    if (it->local) {
      break;
    }
  }

  // TODO(connor) *(it - 1) should have two consecutive newlines

  for (; it != include_list.end(); it++) {
    if (!it->local) {
      error_list.emplace_back(Rule::R_8_E,
        "All non-local includes should appear before any local includes",
        it->line);
    }
  }

  // TODO(connor) *(it - 1) should have two consecutive newlines
}

void check_pre_function_comment(NonCode * non_code) {
  std::regex pre_regex{R"([\/][*]([^\n]*[\n][ ][*])([ ]*[^ ][^\n]*[\n][ ][*]){1,}[\/])"};
  std::smatch results;

  // If there is no comment then it cannot be formatted properly
  if (non_code->contains_comments) {
      // If there are comments get the last one, the one directly
      // after the function and check it against the regex
      if (!std::regex_match(non_code->comments.back(), results, pre_regex)) {
        error_list.emplace_back(Rule::R_7,
          "Function header comment malformed", non_code->end_line - 1);
      }

      if (non_code->non_code_list.size() < 5) {
        error_list.emplace_back(Rule::R_5_E,
          "Function header comment doesn't have proper blank lines "
          "surrounding it", non_code->end_line - 1);
      } else {
        std::vector<NonCode::Type> correct_order = {NonCode::Type::NEWLINE,
                                                    NonCode::Type::NEWLINE,
                                                    NonCode::Type::ML_COMMENT,
                                                    NonCode::Type::NEWLINE,
                                                    NonCode::Type::NEWLINE, };
        auto it = non_code->non_code_list.rbegin();
        for (int i = 0; i < 5; it++, i++) {
          if (*it != correct_order[i]) {
            error_list.emplace_back(Rule::R_5_E,
              "Function header comment doesn't have proper blank lines "
              "surrounding it", non_code->end_line - 1);
          }
        }
      }

      for (auto it = non_code->non_code_list.rbegin();
        it < non_code->non_code_list.rend() - 1; it++) {
        if (*it == NonCode::Type::ML_COMMENT) {
          if (*(it + 1) != NonCode::Type::NEWLINE) {
            error_list.emplace_back(Rule::R_7,
              "Function header comment malformed", non_code->end_line - 1);
          }

          break;
        }
      }

      return;
  }

  error_list.emplace_back(Rule::R_7,
      "Function missing function header comment", non_code->end_line - 1);
}

void check_post_function_comment(NonCode * non_code, std::string name) {
  std::regex post_regex{R"([\/][*][ ]([^ ]*)[(][)][ ][*][\/])"};
  std::smatch results;

  // If there is no comment then it cannot be formatted properly
  if (non_code->contains_comments) {
      // If there are comments get the first one, the one directly
      // after the function and check it against the regex
      // and additionaly check that the name matches properly
      if (!std::regex_match(non_code->comments.front(), results, post_regex) ||
          results[1] != name ||
          non_code->non_code_list[0] != NonCode::Type::SPACE ||
          non_code->non_code_list[1] != NonCode::Type::ML_COMMENT) {
        error_list.emplace_back(Rule::R_5_D,
          "Function footer comment malformed", non_code->start_line - 2);
      } else {
        // Formatted properly, take out the V.B error for this line
        for (auto it = error_list.begin(); it != error_list.end(); it++) {
          if (it->rule == Rule::R_5_B &&
              it->line == (non_code->start_line - 1)) {
            error_list.erase(it);
            break;
          }
        }
      }
      return;
  } else {
    error_list.emplace_back(Rule::R_5_D,
      "Function missing function footer comment", non_code->start_line - 1);
  }
}

void check_function_comments(void) {
  const auto& decls = tu->decls;
  const auto& non_codes = tu->non_codes;
  for (std::size_t i = 0; i < decls.size(); i++) {
    if (dynamic_cast<FunctionDefinition *>(decls[i]) != NULL) {
      check_pre_function_comment(non_codes[i]);
      check_post_function_comment(non_codes[i+1],
        dynamic_cast<FunctionDefinition *>(decls[i])->decl->name);
    }
  }
}

void check_header_guard(void) {
  if (linted_file_type != FileType::C_HEADER) {
    return;
  }

  fs::path abs_path = fs::absolute(file_to_check);
  if (pid_t pid = fork(); pid == 0) {
    int fd = open("/dev/null", O_WRONLY);
    dup2(fd, 1);
    dup2(fd, 2);
    execlp("gcc", "gcc", "-o", "/dev/null", "-c", abs_path.native().c_str(), NULL);
    std::cerr << "Failed to execute gcc to test that each header compiles on "
      "their own\n";
  } else if (pid > 0) {
    int status;
    waitpid(pid, &status, 0);
    if (WEXITSTATUS(status) == EXIT_FAILURE) {
      error_list.emplace_back(Rule::R_8_B, "Every .h must compile on its own");
    }
  } else {
    std::cerr << "Failed to fork another process to test that each header "
      "compiles on their own\n";
  }

  std::string header_name = file_to_check.filename().string();
  std::transform(header_name.begin(), header_name.end(),
      header_name.begin(), [](auto c) {
        return c == '.' ? '_' : std::toupper(c);});


  // Check that there is an
  //
  // #ifndef FOO_H
  //
  // line
  auto it = std::find_if(define_list.begin(), define_list.end(),
      [&](auto& x) {
        return x.identifier == header_name && x.type == DefineType::IFNDEF;});
  if (it == define_list.end()) {
    error_list.emplace_back(Rule::R_8_C, "Include guard #ifndef missing", 0);
  } else if (it->line != 0) {
    error_list.emplace_back(Rule::R_8_C,
      "#ifndef line should be the first line in the file", it->line);
  }

  // Check that there is an
  //
  // #define FOO_H
  //
  // line
  it = std::find_if(define_list.begin(), define_list.end(),
      [&](auto& x) {
        return x.identifier == header_name && x.type == DefineType::DEFINE;});
  if (it == define_list.end()) {
    error_list.emplace_back(Rule::R_8_C, "Include guard #define missing", 0);
  } else if (it->line != 1) {
    error_list.emplace_back(Rule::R_8_C,
      "#define line should be the second line in the file", it->line);
  }

  // Check that there is an
  //
  // #endif
  //
  // line at the end of the file
  if (define_list.empty() || define_list.back().type != DefineType::ENDIF) {
    error_list.emplace_back(Rule::R_8_C,
      "Header file should end with #endif closing out the header guard", 0);
  }
}

void check_constant_body(std::string constant, int lineno) {
  // remove comments
  std::regex comment_regex{R"(([/][*]([^*]*|[*]+[^/])+[*][/])|(//.*))"};
  constant = std::regex_replace(constant, comment_regex, "");

  // trim whitespace
  constant.erase(constant.begin(),
      std::find_if(constant.begin(), constant.end(), [](int ch) {
      return !std::isspace(ch);
  }));
  constant.erase(std::find_if(constant.rbegin(), constant.rend(), [](int ch) {
      return !std::isspace(ch);
  }).base(), constant.end());

  if (constant.empty()) {
    return;
  }

  // Disallows the following:
  // number not in (<num>) format
  // or
  // a string not in "string" format
  // or
  // a character not in '\<char>' format
  std::regex bad_number_regex{R"(([^(]-?[0-9]*(\.[0-9]*)?[^)]))"}; // TODO: Might want to add 0b and other prefixes/operators like ~
  std::regex bad_string_regex{R"((\(\"[^"]*\"\))|([a-zA-Z0-9\s]*[a-zA-Z]+[a-zA-Z0-9\s]*))"}; // TODO Should probably make this better
  std::regex bad_character_constant{R"((\'.\')|(\(\'.\'\)))"};
  std::smatch results;

  if (std::regex_match(constant, results, bad_number_regex) ||
      std::regex_match(constant, results, bad_string_regex)) {
    
    error_list.emplace_back(Rule::R_1_C,
        "Literal \"" + constant + "\": Doesn't match the required format",
        lineno);
  }

  if (std::regex_match(constant, results, bad_character_constant)) {
      error_list.emplace_back(Rule::R_1_C, "Single human readable characters"
        " should not be defined", lineno);
  } 
}

void check_constant_name(std::string id, int lineno) {
  std::vector<Error> errors;

  std::regex constant_regex{R"([_]*[A-Z0-9][A-Z0-9_]*)"};
  std::smatch results;
  if (!std::regex_match(id, results, constant_regex) || id.length() < 2) {
    error_list.emplace_back(Rule::R_1_C,
        "Constant \"" + id + "\": Doesn't match the required format",
        lineno);
  }
}

void check_for_tabs(std::vector<std::string> file_lines) {
  int lineno = 0;
  for (auto& line : file_lines) {
    if (line.back() == ' ' || line.back() == '\t') {
      error_list.emplace_back(Rule::R_3_E,
        "Trailing whitespace is not allowed", lineno);
    }

    if (line.length() > 80) {
      error_list.emplace_back(Rule::R_2_A,
        "Line length should be less than or equal to 80 characters.", lineno);
    }

    for (char& c : line) {
      if (c == '\t') {
        error_list.emplace_back(Rule::R_11_A,
          "Tabs should not be used", lineno);
        break;
      }
    }
    lineno++;
  }
}

void dump_variable_names() {
  std::cout << "\nVariable List" << std::endl;
  std::cout << "-------------" << std::endl;
  for (auto s : variable_list) {
    std::cout << s << std::endl;
  }
  std::cout << "-------------" << std::endl << std::endl;
}

void check_function_length(int first_lineno, int last_lineno) {
  // TODO(brian) add config for JSON to set maxlen
  int maxlen = 50;
  if ((function_length.getValue() || all.getValue()) &&
      std::abs(last_lineno - first_lineno) > maxlen) {
    error_list.emplace_back(Rule::R_2_B,
      "Function length should not exceed " + std::to_string(maxlen) +
      ".", first_lineno, Error::SeverityLevel::WARN);
  }
}

void print_function_headers() {
  bool rule_7_violated = false;

  for (auto err : error_list) {
    if (err.rule == Rule::R_7) {
      rule_7_violated = true;
      break;
    }
  }

  if (!rule_7_violated) {
    // Get all headers
    const auto& decls = tu->decls;
    const auto& non_codes = tu->non_codes;
    for (std::size_t i = 0; i < decls.size(); i++) {
      if (dynamic_cast<FunctionDefinition *>(decls[i]) != NULL &&
          (non_codes[i])->contains_comments) {
        std::cout << "Function header for " <<
          dynamic_cast<FunctionDefinition *>(decls[i])->decl->name << std::endl;
        std::cout << (non_codes[i])->comments.back() << std::endl << std::endl;
      }
    }
  }
}

void check_do_while(NonCode *indent, int lineno) {
  if (indent->contains_newlines) {
    error_list.emplace_back(Rule::R_4_C,
      "While in Do While must be on same line as closing brace.", lineno);
  }
}

void check_comment_besides_code(NonCode *comment, int lineno) {
  if (!same_line_comment.getValue() && !all.getValue()) {
    return;
  }

  // Check for duplicates
  for (auto it = error_list.begin(); it != error_list.end(); it++) {
    if (it->rule == Rule::R_5_B && it->line == lineno) {
      return;
    }
  }

  for (auto it = comment->non_code_list.begin();
    it != comment->non_code_list.end(); it++) {
    if (*it == NonCode::Type::NEWLINE) {
      return;
    } else if (*it == NonCode::Type::ML_COMMENT ||
        *it == NonCode::Type::SL_COMMENT) {
      error_list.emplace_back(Rule::R_5_B,
        "In general comments should be above code, not besides it", lineno);
    }
  }
}

void print_normal_comments() {
  bool delete_above = true;
  bool delete_below = true;

  for (auto err : error_list) {
    if (err.rule == Rule::R_7) {
      delete_above = false;
    }

    if (err.rule == Rule::R_5_D) {
      delete_below = false;
    }
  }

  if (delete_above || delete_below) {
    // iterate through all functions
    const auto& decls = tu->decls;
    const auto& non_codes = tu->non_codes;
    for (std::size_t i = 0; i < decls.size(); i++) {
      if (dynamic_cast<FunctionDefinition *>(decls[i]) != NULL) {
        if (delete_above) {
          std::string to_delete = non_codes[i]->comments.back();
          to_delete =
            to_delete.substr(2, non_codes[i]->comments.back().length());

          auto it =
            std::find(comment_list.begin(), comment_list.end(), to_delete);
          comment_list.erase(it);
        }

        if (delete_below) {
          std::string to_delete = non_codes[i+1]->comments[0];
          to_delete = to_delete.substr(2, non_codes[i+1]->comments[0].length());

          auto it =
            std::find(comment_list.begin(), comment_list.end(), to_delete);
          comment_list.erase(it);
        }
      }
    }
  }

  std::cout << "\nNon function header comments" << std::endl;
  std::cout << "----------------------------" << std::endl;

  for (auto com : comment_list) {
    std::cout << com << std::endl;
  }

  std::cout << "----------------------------" << std::endl;
}

std::vector<std::string> check_for_errors(std::string filepath) {
  error_list.clear();
  include_list.clear();
  define_list.clear();
  statement_list.clear();
  variable_list.clear();
  comment_list.clear();

  file_to_check = fs::path(filepath);

  if (std::string ext = file_to_check.extension(); ext == ".c") {
    linted_file_type = FileType::C_SOURCE;
  } else if (ext == ".h") {
    linted_file_type = FileType::C_HEADER;
  } else {
    std::cout << "Unsupported file type" << ext << "\n";
    exit(1);
  }

  /*
   * Execute the command:
   *  egrep <regex for includes> <target file> |
   *  gcc -E -I <include1> ... -I <includeN> -xc -
   *
   * and pass the following output into the get_type parser by opening the
   * pipe as the FILE handle get_typein
   */

  /*
   * Run grep to get all of the includes
   *
   * Have grep open the target file and filter its contents into a pipe, to
   * be read by gcc
   */
  int inter_pipe[2];
  if (pipe(inter_pipe) < 0) {
    perror("pipe: ");
    exit(1);
  }
  if (pid_t grep_pid = fork(); grep_pid == 0) {
    // Write to the pipe gcc will read from
    dup2(inter_pipe[1], 1);

    // Allow only include statements
    const char * include_regex =
      R"(^#[ \t]*include[ \t]*[<"][\/a-zA-Z0-9_.-]+[">][ \t]*$)";
    execlp("egrep", "egrep", include_regex, file_to_check.string().c_str(), NULL);

    // Should never reach this point
    std::cerr << "Failed to execute egrep\n";
    exit(1);
  } else if (grep_pid < 0) {
    std::cerr << "Failed to fork for egrep\n";
    exit(1);
  }
  close(inter_pipe[1]);

  /*
   * Run gcc to preprocess the files
   *
   * Have gcc read the input from the pipe as C code. Add any include directories
   * and then write the output of running the preprocessor into the output_pipe
   * to be parsed by the get_types parser
   */
  int output_pipe[2];
  if (pipe(output_pipe) < 0) {
    perror("pipe: ");
    exit(1);
  }
  pid_t gcc_pid = fork();
  if (gcc_pid == 0) {
    // Read from grep and write to the linter process
    dup2(inter_pipe[0], 0);
    dup2(output_pipe[1], 1);

    // Build up the command as we have a variable number of args
    std::vector<const char *> gcc_command = {"gcc", "-E", "-xc"};
    for (auto & incude_dir : include_paths.getValue()) {
      gcc_command.push_back("-I");
      gcc_command.push_back(incude_dir.c_str());
    }
    gcc_command.push_back("-");
    gcc_command.push_back(NULL);

    // const_cast as this will never be used again in this process
    execvp("gcc", const_cast<char * const *>(gcc_command.data()));
    std::cerr << "Failed to execute gcc\n";
    exit(1);
  } else if (gcc_pid < 0) {
    std::cerr << "Failed to fork for gcc\n";
    exit(1);
  }
  close(inter_pipe[0]);
  close(output_pipe[1]);

  // Open the pipe as a FILE to be parsed
  get_typein = fdopen(output_pipe[0], "r");
  if (get_typein == NULL) {
    std::cerr << "Failed to open pipe as input file to parse\n";
    exit(1);
  }

  // Actualy parse the input
  get_typeparse();

  // Ensure that the gcc processes exited without failure
  int return_code;
  waitpid(gcc_pid, &return_code, 0);
  if (WEXITSTATUS(return_code) == EXIT_FAILURE) {
    std::cerr << "Failed to preprocess file with gcc\n";
    exit(1);
  }

  if (dump_types.getValue()) {
    std::cout << "Defined Types:\n";
    std::cout << "----------------\n";
    for (auto type : defined_types) {
      std::cout << type << "\n";
    }
    std::cout << "----------------\n";
  }

  std::vector<std::string> file_lines;
  std::string line;
  for (std::fstream fin(file_to_check); std::getline(fin, line);) {
    file_lines.push_back(line);
  }
  yyin = fopen(file_to_check.c_str(), "r+");
  if (yyin == NULL) {
    exit(1);
  }
  yyparse();

  check_headers();
  check_header_guard();
  check_for_tabs(file_lines);
  check_function_comments();
  tu->check_indents(0, 2);
  return file_lines;
}

std::vector<Error> get_errors() {
  return error_list;
}

int calculate_score(int deduction, int limit) {
  std::set<Rule> broken_rules;

  for (const auto& error : error_list) {
    if (broken_rules.find(error.rule) == broken_rules.end()) {
      broken_rules.insert(error.rule);
    }
  }

  return std::max(0, limit - static_cast<int>(broken_rules.size() * deduction));
}

template <typename Enumeration>
static typename std::underlying_type<Enumeration>::type
  as_integer(Enumeration const value) {
    return static_cast<typename std::underlying_type<Enumeration>::type>(value);
}

#ifndef TESTING
int main(int argc, char **argv) {
  try {
    cmd.add(include_paths);
    cmd.add(file_args);

    cmd.parse(argc, argv);

    std::vector<std::string> file_names = file_args.getValue();
#ifdef DEBUG
    yydebug = debug_switch.getValue();
#else
    if (debug_switch.getValue()) {
      std::cerr << "Project not built with lex/yacc debug info\n";
      std::exit(1);
    }
#endif

    const std::string& file_name = file_names[0];

    std::vector<std::string> file_lines =
      check_for_errors(std::string(file_name));

    if (dump_code.getValue()) {
      tu->print();
      exit(0);
    }

    if (variable_switch.getValue() || all.getValue()) {
      dump_variable_names();
    }

    if (function_header.getValue() || all.getValue()) {
      print_function_headers();
    }

    if (print_comments.getValue() || all.getValue()) {
      print_normal_comments();
    }

    if (sort_by_error.getValue()) {
      std::sort(error_list.begin(), error_list.end(),
          [](auto& x, auto& y) {
            return as_integer(x.rule) < as_integer(y.rule);});
    } else {
      std::sort(error_list.begin(), error_list.end(),
          [](auto& x, auto& y) {return x.line < y.line;});
    }

    std::cout << std::endl << "Error List" << std::endl;
    std::cout << "----------------------------" << std::endl;
    for (auto& error : error_list) {
      error.print(file_lines);
    }
    std::cout << "----------------------------" << std::endl;

    if (dump_score.getValue() || all.getValue()) {
      int deduction = calculate_score(2, 20);
      std::cout << "Linter Score: " << deduction << "\n";
    }
  } catch (TCLAP::ArgException &e) {
    std::cerr << "error: " << e.error() << " for arg " <<
      e.argId() << std::endl;
    std::exit(1);
  }

  delete tu;
}
#endif
