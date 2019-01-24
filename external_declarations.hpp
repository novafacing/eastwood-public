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

#ifndef EXTERNAL_DECLARATIONS_HPP_
#define EXTERNAL_DECLARATIONS_HPP_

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
  explicit PoundIfDef(std::string id) : id(id) {}

  virtual void print(void);
};

struct PoundIfNDef : ExternalDeclaration {
  std::string id;
  explicit PoundIfNDef(std::string id) : id(id) {}

  virtual void print(void);
};

struct PoundEndIf : ExternalDeclaration {
  virtual void print(void);
};

#endif  // EXTERNAL_DECLARATIONS_HPP_
