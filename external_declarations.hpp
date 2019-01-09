#ifndef EXTERNAL_DECLARATIONS_HPP
#define EXTERNAL_DECLARATIONS_HPP

#include <iostream>
#include <string>
#include <vector>

#include "declarators.hpp"
#include "statements.hpp"

struct ExternalDeclaration {
//  std::size_t line;
// ExternalDeclaration(std::size_t line) {
//
//  }
  virtual void print(void) const {
    std::cout << "Not supported\n";
  };
};

struct FunctionDefinition : ExternalDeclaration {
  Declarator* decl;

  FunctionDefinition(Declarator* decl) : decl(decl) {}
};

struct Declaration : ExternalDeclaration, Statement_ {
  std::vector<DeclarationSpecifier *> * decl_specs;
  std::vector<InitDeclarator *> * init_decl_list;

  Declaration(std::vector<DeclarationSpecifier *> * decl_specs,
      std::vector<InitDeclarator *> * init_decl_list = NULL) :
    decl_specs(decl_specs), init_decl_list(init_decl_list)  {}
};

struct PoundInclude : ExternalDeclaration {
  std::string include;
  bool local;
  PoundInclude(std::string include, bool local) : include(include),
    local(local) {}

  void print(void) const {
    std::cout << "#include " << (local ? "\"" : "<") << include <<
      (local ? "\"" : ">") << "\n";
  }
};

struct PoundDefine : ExternalDeclaration, Statement_ {
  std::string id;
  std::string body;
  PoundDefine(std::string id, std::string body) : id(id), body(body) {}

  void print(void) const {
    std::cout << "#define " << id << " " << body << "\n";
  }
};

struct PoundIfDef : ExternalDeclaration {
  std::string id;
  PoundIfDef(std::string id) : id(id) {}

  void print(void) const {
    std::cout << "#ifdef " << id << "\n";
  }
};

struct PoundIfNDef : ExternalDeclaration {
  std::string id;
  PoundIfNDef(std::string id) : id(id) {}

  void print(void) const {
    std::cout << "#ifndef " << id << "\n";
  }
};

struct PoundEndIf : ExternalDeclaration {
  void print(void) const {
    std::cout << "#endif\n";
  }
};

#endif // EXTERNAL_DECLARATIONS_HPP
