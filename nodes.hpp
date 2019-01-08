#ifndef NODES_HPP
#define NODES_HPP

#include <vector>

#include "non_code.hpp"
#include "directives.hpp"
#include "statements.hpp"
#include "expressions.hpp"
#include "declarators.hpp"
#include "external_declarations.hpp"

extern int yylineno;


struct TranslationUnit {
  /*
   * This is a list of declarations and non_code blocks, which make up the file
   */
  std::vector<ExternalDeclaration *> decls;
  std::vector<NonCode *> non_codes;

  TranslationUnit* add_declaration(ExternalDeclaration * decl) {
    decls.push_back(decl);
    return this;
  }

  TranslationUnit * add_non_code(NonCode * non_code) {
    non_codes.push_back(non_code);
    return this;
  }

  void print(void) const {
    for (const auto& decl : decls) {
      decl->print();
    }
  }
};

#endif  // NODES_HPP
