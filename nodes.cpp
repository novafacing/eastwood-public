#include "nodes.hpp"

#include <vector>

/**************************************
 * TranslationUnit
 **************************************
 */
TranslationUnit* TranslationUnit::add_declaration(ExternalDeclaration * decl) {
  decls.push_back(decl);
  return this;
}

TranslationUnit * TranslationUnit::add_non_code(NonCode * non_code) {
  non_codes.push_back(non_code);
  return this;
}

TranslationUnit::~TranslationUnit() {
  for (auto decl : decls) {
    delete decl;
  }

  for (auto nc : non_codes) {
    delete nc;
  }
}
