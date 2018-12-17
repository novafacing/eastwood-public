#include <stdio.h>
#include <vector>
#include <string>
#include <optional>
#include <regex>

#include "error.hpp"
#include "nodes.hpp"

std::vector<std::string> symtab;

std::vector<Error> error_list;

std::vector<Error> check_variable(Declarator * decl) {
  std::regex local_regex{R"([a-z][a-z_]*)"};
  std::smatch results;
  if (std::regex_match(decl->name, results, local_regex)) {
    return {};
  } else {
    return {{Rule::R_1_A,
      "\"" + decl->name + "\": Doesn't match the required format"}};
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
        "\"" + decl->name + "\": Doesn't match the required format");
  }

  std::vector<Error> variable_errors = check_variable(decl);
  errors.insert(errors.end(), variable_errors.begin(), variable_errors.end());

  return errors;
}

int yyparse(void);

int main(void) {
  yyparse();
  for (auto& error : error_list) {
    error.print();
  }
}
