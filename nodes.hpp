#ifndef NODES_HPP
#define NODES_HPP

#include <vector>

#include "non_code.hpp"
#include "directives.hpp"
#include "statements.hpp"
#include "declarators.hpp"
#include "expressions.hpp"
#include "external_declarations.hpp"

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

  virtual ~TranslationUnit() {
    for (auto decl : decls) {
      delete decl;
    }

    for (auto nc : non_codes) {
      delete nc;
    }
  }

  virtual void print(void);
  virtual void check_indents(int, int);
};

#endif  // NODES_HPP
