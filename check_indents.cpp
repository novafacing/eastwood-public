#include <vector>

#include "linter.hpp"
#include "nodes.hpp"
#include "error.hpp"

static void check_iteration_statement(NonCode * nc, Statement_ *body, int level, int increase);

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
    error_list.emplace_back(Rule::R_4_A, "Indentation error", line);
  }
}

static void check_indent_level(int level, const NonCode * nc) {
  check_indent_level(level, nc->non_code_list, nc->start_line);
}

void TranslationUnit::check_indents(int current_level, int increase) {
  for (auto& decl: decls) {
    if (decl == NULL) {
      continue;
    }

    if (dynamic_cast<FunctionDefinition *>(decl) != NULL) {
      (dynamic_cast<FunctionDefinition *>(decl))->statement->check_indents(current_level + increase, increase);
    }
  }

  for (auto it = non_codes.begin(); it != non_codes.end() - 1; it++) {
    if ((*it)->non_code_list.back() != NonCode::Type::NEWLINE) {
      error_list.emplace_back(Rule::R_4_A, "Indentation error", (*it)->start_line);
    }
  }
}

void CompoundStatement::check_indents(int current_level, int increase) {
  for (auto& stat : *(statements)) {
    stat->check_indents(current_level, increase);
  }

  for (auto it = non_codes->begin(); it != non_codes->end() - 1; it++) {

    int temp = current_level;
    auto rev = (*it)->non_code_list.rbegin();
    for (; rev != (*it)->non_code_list.rend(); rev++) {
      if ((*rev) == NonCode::Type::SPACE) {
        temp--;
      } else {
        break;
      }
    }

    if (temp != 0 || rev == (*it)->non_code_list.rend() || *(rev) != NonCode::Type::NEWLINE) {
      error_list.emplace_back(Rule::R_4_A, "Indentation error", (*it)->start_line);
    }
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
    if (!dynamic_cast<CaseLabelStatement *>(*s_it)) {
      statement_indent_level += increase;
    }

    // Flag errors
    check_indent_level(statement_indent_level, *nc_it);

    // Recursively check child statements
    (*s_it)->check_indents(statement_indent_level + increase, increase);
  }
}

void CaseStatement::check_indents(int current_level, int increase) {
  // TODO check last_noncode

  if (dynamic_cast<CompoundStatement *>(body)) {
    dynamic_cast<CompoundStatement *>(body)->
      case_check_indents(current_level + increase, increase);
  } else {
    body->check_indents(current_level + increase, increase);
  }
}

void WhileStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, body, current_level, increase);
}

void IfStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, left, current_level, increase);
  check_iteration_statement(last_noncode, right, current_level, increase);
}

void ForStatement::check_indents(int current_level, int increase) {
  check_iteration_statement(last_noncode, body, current_level, increase);
}

void CaseLabelStatement::check_indents(int current_level, [[maybe_unused]] int increase) {
  check_indent_level(current_level, last_noncode);
}

static void check_iteration_statement(NonCode * nc, Statement_ *body, int level, int increase) {
  //TODO
  int temp = level;
  auto rev = (nc)->non_code_list.rbegin();
  for (; rev != (nc)->non_code_list.rend(); rev++) {
    if ((*rev) == NonCode::Type::SPACE) {
      temp--;
    } else {
      break;
    }
  }

  if (temp != 0 || rev == (nc)->non_code_list.rend() || *(rev) != NonCode::Type::NEWLINE) {
    error_list.emplace_back(Rule::R_4_A, "Indentation error", (nc)->start_line);
  }

}
