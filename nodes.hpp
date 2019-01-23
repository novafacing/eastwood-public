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
  /* Data Members */
  std::vector<ExternalDeclaration *> decls;
  std::vector<NonCode *> non_codes;

  /* Constructors & Destructors */
  virtual ~TranslationUnit();

  /* Accessors & Mutators */
  TranslationUnit* add_declaration(ExternalDeclaration * decl);
  TranslationUnit * add_non_code(NonCode * non_code);

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

#endif  // NODES_HPP
