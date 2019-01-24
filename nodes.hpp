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

#ifndef NODES_HPP_
#define NODES_HPP_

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

#endif  // NODES_HPP_
