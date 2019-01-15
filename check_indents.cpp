#include "linter.hpp"
#include "nodes.hpp"
#include "error.hpp"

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

void WhileStatement::check_indents([[maybe_unused]] int current_level, [[maybe_unused]] int increase) {
  return;  
}

void IfStatement::check_indents([[maybe_unused]] int current_level, [[maybe_unused]] int increase) {
  return;  
}

void ForStatement::check_indents([[maybe_unused]] int current_level, [[maybe_unused]] int increase) {
  return;
}
