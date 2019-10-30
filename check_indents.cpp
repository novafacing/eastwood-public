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

#include <vector>

#include "linter.hpp"
#include "nodes.hpp"
#include "statements.hpp"
#include "error.hpp"

static void check_iteration_statement(NonCode * nc, Statement_ *body,
  int level, int increase);

static void check_indent_level(int level,
  const std::vector<NonCode::Type>& nc_list,
  std::size_t line) {
  int temp = level;
  auto rev = nc_list.rbegin();
  for (; rev != nc_list.rend(); rev++) {
    if ((*rev) == NonCode::Type::SPACE) {
      temp--;
    } else {
      break;
    }
  }

  if (temp != 0 || rev == nc_list.rend() || *(rev) != NonCode::Type::NEWLINE) {
    error_list.emplace_back(Rule::R_4_A, "Indentation error", line - 1);
  }
}

static void check_indent_level(int level, const NonCode * nc) {
  check_indent_level(level, nc->non_code_list, nc->start_line);
}

void TranslationUnit::check_indents(int current_level, int increase) {
  for (auto& decl : decls) {
    if (decl == NULL) {
      continue;
    }

    if (dynamic_cast<FunctionDefinition *>(decl) != NULL) {
      (dynamic_cast<FunctionDefinition *>(decl))->
        statement->check_indents(current_level + increase, increase);
    }
  }

  for (auto it = non_codes.begin(); it != non_codes.end()-1; it++) {
    if ((*it)->non_code_list.size() == 0) {
      continue;
    }

    if ((*it)->non_code_list.back() != NonCode::Type::NEWLINE) {
      error_list.emplace_back(Rule::R_4_A,
        "Indentation error", (*it)->start_line);
    }
  }
}

static void check_nested_statement(Statement_ * stmt, NonCode * nc,
  int current_level, int increase) {
  if (!dynamic_cast<PoundDefine *>(stmt)) {
    // Flag errors
    check_indent_level(current_level, nc);

    // Recursively check child statements
    (stmt)->check_indents(current_level + increase, increase);
  }
}

void CompoundStatement::check_indents(int current_level, int increase) {
  /*
   * Coiterate over the statements and their non_codes.
   */
  auto s_it = statements->begin();
  auto nc_it = non_codes->begin();
  for (; s_it != statements->end(); s_it++, nc_it++) {
    check_nested_statement(*s_it, *nc_it, current_level, increase);
  }
}

void CompoundStatement::case_check_indents(int current_level, int increase) {
  /*
   * Coiterate over the statements and their non_codes. If a statement is not a
   * case label then it should be indented one step further
   */
  auto s_it = statements->begin();
  auto nc_it = non_codes->begin();
  for (; s_it != statements->end(); s_it++, nc_it++) {
    // Compute the indent level based on statement type
    int statement_indent_level = current_level;
    if (!dynamic_cast<CaseLabelStatement *>(*s_it) &&
        !dynamic_cast<DefaultLabelStatement *>(*s_it)) {
      statement_indent_level += increase;
    }

    check_nested_statement(*s_it, *nc_it, statement_indent_level, increase);
  }
}

void CaseStatement::check_indents(int current_level, int increase) {
  // TODO(brian) check last_noncode

  if (dynamic_cast<CompoundStatement *>(body)) {
    dynamic_cast<CompoundStatement *>(body)->
      case_check_indents(current_level, increase);
  } else {
    body->check_indents(current_level + increase, increase);
  }
}

void WhileStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, body, current_level, increase);
}

void IfStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, left, current_level, increase);
  if (right) {
    check_iteration_statement(last_noncode, right, current_level, increase);
  }
}

void ForStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, body, current_level, increase);
}

void CaseLabelStatement::check_indents(int current_level,
  [[maybe_unused]] int increase) {
  if (dynamic_cast<CompoundStatement *>(nested_stmt) != NULL) {
    if (!last_noncode->single_space()) {
      check_indent_level(current_level - increase, last_noncode);
    }

    CompoundStatement *real = dynamic_cast<CompoundStatement *>(nested_stmt);
    real->check_indents(current_level, increase);
  } else {
    check_indent_level(current_level, last_noncode);
    nested_stmt->check_indents(current_level + increase, increase);
  }
}

static void check_iteration_statement(NonCode * nc, Statement_ *body,
  int level, int increase) {
  if (body == NULL) {
    return;
  }

  CompoundStatement * comp_stmt = dynamic_cast<CompoundStatement *>(body);
  IfStatement * if_stmt = dynamic_cast<IfStatement *>(body);

  if (comp_stmt == NULL && if_stmt == NULL) {
    error_list.emplace_back(Rule::R_4_A,
      "Iteration statement body must be enclosed in braces", (nc)->start_line);

    return;
  }

  if (if_stmt) {
    if_stmt->check_indents(level, increase);
  } else if (comp_stmt) {
    if ((nc)->contains_newlines) {
      error_list.emplace_back(Rule::R_4_A,
        "Must have opening brace of iteration/selection statement on same line as structure, flow or control command",
        (nc)->start_line);
    }

    auto stat_it = comp_stmt->statements->begin();
    auto noncode_it = comp_stmt->non_codes->begin();

    for (; stat_it != comp_stmt->statements->end(); stat_it++, noncode_it++) {
      check_indent_level(level, *noncode_it);
      (*stat_it)->check_indents(level + increase, increase);
    }

    if (noncode_it != comp_stmt->non_codes->end()) {
      check_indent_level(level - increase, *noncode_it);
    }
  }
}
