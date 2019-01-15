#ifndef EXTERNAL_DECLARATIONS_HPP
#define EXTERNAL_DECLARATIONS_HPP

#include <iostream>
#include <string>
#include <vector>

#include "declarators.hpp"
#include "statements.hpp"

struct ExternalDeclaration {
  virtual ~ExternalDeclaration() {}
  virtual void print(void) = 0;
};

struct Declaration : ExternalDeclaration, Statement_ {
  std::vector<DeclarationSpecifier *> * decl_specs;
  std::vector<InitDeclarator *> * init_decl_list;

  Declaration(std::vector<DeclarationSpecifier *> * decl_specs,
      std::vector<InitDeclarator *> * init_decl_list = NULL) :
    decl_specs(decl_specs), init_decl_list(init_decl_list)  {}

  virtual ~Declaration() {
    for (auto decl_spec : *decl_specs) {
      delete decl_spec;
    }
    delete decl_specs;

    if (init_decl_list) {
      for (auto init_decl : *init_decl_list) {
        delete init_decl;
      }
      delete init_decl_list;
    }
  }

  virtual void print(void);
};

struct FunctionDefinition : ExternalDeclaration {
  std::vector<DeclarationSpecifier *> * decl_specs;
  Declarator* decl;
  std::vector<Declaration *> * decls;
  Statement_ * statement;

  FunctionDefinition(
    std::vector<DeclarationSpecifier *> * decl_specs,
    Declarator* decl,
    std::vector<Declaration *> * decls,
    Statement_ * statement) :
    decl_specs(decl_specs), decl(decl), decls(decls), statement(statement) {}

  virtual ~FunctionDefinition() {
    for (auto decl_spec : *decl_specs) {
      delete decl_spec;
    }
    delete decl_specs;

    delete decl;

    if (decls) {
      for (auto declaration : *decls) {
        delete declaration;
      }
      delete decls;
    }

    delete statement;
  }

  virtual void print(void);
};

struct PoundInclude : ExternalDeclaration {
  std::string include;
  bool local;
  PoundInclude(std::string include, bool local) : include(include),
    local(local) {}

  virtual void print(void);
};

struct PoundDefine : ExternalDeclaration, Statement_ {
  std::string id;
  std::string body;
  PoundDefine(std::string id, std::string body) : id(id), body(body) {}

  virtual void print(void);
};

struct PoundIfDef : ExternalDeclaration {
  std::string id;
  PoundIfDef(std::string id) : id(id) {}

  virtual void print(void);
};

struct PoundIfNDef : ExternalDeclaration {
  std::string id;
  PoundIfNDef(std::string id) : id(id) {}

  virtual void print(void);
};

struct PoundEndIf : ExternalDeclaration {

  virtual void print(void);
};

#endif // EXTERNAL_DECLARATIONS_HPP
