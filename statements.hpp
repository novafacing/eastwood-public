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

#ifndef STATEMENTS_HPP_
#define STATEMENTS_HPP_

/* C++ System */
#include <string>
#include <tuple>
#include <vector>

/* Project */
#include "expressions.hpp"
#include "non_code.hpp"

enum class StatementType {
  CONSTANT_DEFINITION,
  VARIABLE_DECLARATION,
  OTHER,
};

// TODO(brian) remove
struct Statement {
  StatementType type;
  std::string name;
  explicit Statement(StatementType type, std::string name = "") :
    type(type), name(name) {}
};

struct Statement_ {
  /* Data Members */

  /* Constructors & Destructors */
  virtual ~Statement_();

  /* AST Passes */
  virtual void print(void) = 0;
  virtual void check_indents([[maybe_unused]] int current_level,
    [[maybe_unused]] int increase);
};

struct ExpressionStatement : Statement_ {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit ExpressionStatement(Expression * expr);
  virtual ~ExpressionStatement();

  /* AST Passes */
  virtual void print(void);
};

struct LabeledStatement : Statement_ {
  /* Data Members */
  Statement_ * nested_stmt;

  /* Constructors & Destructors */
  explicit LabeledStatement(Statement_ * stmt);
  virtual ~LabeledStatement();

  /* AST Passes */
};

struct GotoLabelStatement : LabeledStatement {
  /* Data Members */
  std::string id;

  /* Constructors & Destructors */
  GotoLabelStatement(std::string id, Statement_ * stmt);

  /* AST Passes */
  virtual void print(void);
};

struct CaseLabelStatement : LabeledStatement {
  /* Data Members */
  Expression * expr;
  NonCode * last_noncode;

  /* Constructors & Destructors */
  CaseLabelStatement(Expression * expr, Statement_ * stmt,
    NonCode * last_noncode);
  virtual ~CaseLabelStatement();

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

struct DefaultLabelStatement : LabeledStatement {
  /* Data Members */

  /* Constructors & Destructors */
  explicit DefaultLabelStatement(Statement_ * stmt);

  /* AST Passes */
  virtual void print(void);
};

struct GotoStatement : Statement_ {
  /* Data Members */
  std::string id;

  /* Constructors & Destructors */
  explicit GotoStatement(std::string id);

  /* AST Passes */
  virtual void print(void);
};

struct JumpStatement : Statement_ {
  /* Data Members */
  enum class Type {
    BREAK,
    CONTINUE,
  } type;

  /* Constructors & Destructors */
  explicit JumpStatement(Type type);

  /* AST Passes */
  virtual void print(void);
};

struct ReturnStatement : Statement_ {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit ReturnStatement(Expression * expr);
  virtual ~ReturnStatement();

  /* AST Passes */
  virtual void print(void);
};

struct SelectionStatement : Statement_ {
  /* Data Members */
  Expression * condition;

  /* Constructors & Destructors */
  explicit SelectionStatement(Expression * condition);
  virtual ~SelectionStatement();

  /* AST Passes */
};

struct IfStatement : SelectionStatement {
  /* Data Members */
  Statement_ * left;
  Statement_ * right;
  NonCode * last_noncode;

  /* Constructors & Destructors */
  IfStatement(Expression * condition, Statement_ * left, Statement_ * right,
    NonCode * last_noncode);
  virtual ~IfStatement();

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

struct CaseStatement : SelectionStatement {
  /* Data Members */
  Statement_ * body;

  /* Constructors & Destructors */
  CaseStatement(Expression * condition,  Statement_ * body);
  virtual ~CaseStatement();

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

struct IterationStatement : Statement_ {
  /* Data Members */
  Expression * condition;
  Statement_ * body;
  NonCode * last_noncode;

  /* Constructors & Destructors */
  IterationStatement(Expression * condition, Statement_ * body,
    NonCode * last_noncode);
  virtual ~IterationStatement();

  /* AST Passes */
};

struct WhileStatement : IterationStatement {
  /* Data Members */
  enum class Type {
    DO_WHILE,
    WHILE,
  } type;

  /* Constructors & Destructors */
  WhileStatement(Expression * condition, Statement_ * body, Type type,
    NonCode * last_noncode);

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

struct ForStatement : IterationStatement {
  /* Data Members */
  Statement_ * initialization;
  Expression * increment;

  /* Constructors & Destructors */
  ForStatement(Statement_ * initialization, Expression * condition,
    Expression * increment, Statement_ * body, NonCode * last_noncode);
  virtual ~ForStatement();

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
};

struct CompoundStatement : Statement_ {
  /* Data Members */
  std::vector<Statement_ *> *statements;
  std::vector<NonCode *> *non_codes;

  /* Constructors & Destructors */
  CompoundStatement(std::tuple<std::vector<Statement_ *> *,
    std::vector<NonCode *> *> *vecs);
  virtual ~CompoundStatement();

  /* AST Passes */
  virtual void print(void);
  virtual void check_indents(int, int);
  virtual void case_check_indents(int, int);
};

#endif  // STATEMENTS_HPP_
