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

#ifndef EXPRESSIONS_HPP_
#define EXPRESSIONS_HPP_

/* C++ System */
#include <iostream>
#include <map>
#include <string>
#include <vector>

/* Cyclic Dependency Forward Declarations */
struct Expression;

/* Project */
#include "declarators.hpp"
#include "check_function_returns.hpp"

struct Expression {
  /* Data Members */

  /* Constructors & Destructors */
  virtual ~Expression() {}

  /* AST Passes */
  virtual void print(void) = 0;
  virtual int check_assignments_in_expr(void) = 0;
  virtual CheckType check_function_returns(
    const std::map<std::string, CheckType>& fn_list);
  static void check_function_returns_child(
    const std::map<std::string, CheckType>& fn_list, Expression * expr);
};

struct PrimaryExpression : Expression {
  /* Data Members */
  enum class Type {
    ID,
    CONSTANT,
    STRING,
    PAREN,
    GENERIC,
  } type;
  std::string expr;

  /* Constructors & Destructors */
  PrimaryExpression(Type type, std::string expr) : type(type), expr(expr) {}

  /* AST Passes */
  int check_assignments_in_expr(void) {
    return 0;
  }

  virtual void print(void);
};

struct ParenExpression : Expression {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit ParenExpression(Expression * expr);
  virtual ~ParenExpression();

  /* AST Passes */
  int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct PostfixExpression : Expression {
  /* Constructors & Destructors */
  virtual ~PostfixExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return 0;
  }
};

struct StructInitExpr : PostfixExpression {
  /* Data Members */
  TypeName * name;
  InitializerList * initializer_list;

  /* Constructors & Destructors */
  StructInitExpr(TypeName * name, InitializerList * initializer_list);
  virtual ~StructInitExpr();

  /* AST Passes */
  virtual void print(void);
};

struct FunctionCall : PostfixExpression {
  /* Data Members */
  std::vector<Expression *> * args;

  /* Constructors & Destructors */
  explicit FunctionCall(std::vector<Expression *> * args);
  virtual ~FunctionCall();

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    int child_assignments = 0;
    for (auto exp : *args) {
      child_assignments += exp->check_assignments_in_expr();
    }
    return child_assignments;
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct ArrayAccess : PostfixExpression {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit ArrayAccess(Expression * expr);
  virtual ~ArrayAccess();

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct StructAccess : PostfixExpression {
  /* Data Members */
  std::string field;
  bool pointer;

  /* Constructors & Destructors */
  StructAccess(std::string field, bool pointer);

  /* AST Passes */
  virtual void print(void);
};

struct IncPostfixExpr : PostfixExpression {
  // Default destructable

  virtual void print(void);
};

struct DecPostfixExpr : PostfixExpression {
  // Default destructable

  virtual void print(void);
};

struct PostfixExpressions : Expression {
  /* Data Members */
  std::vector<Expression *> * postfix_expressions;

  /* Constructors & Destructors */
  PostfixExpressions();
  virtual ~PostfixExpressions();

  /* AST Passes */
  void push_back(Expression * pe) {
    postfix_expressions->push_back(pe);
  }

  virtual int check_assignments_in_expr(void) {
    int n_assignments = 0;
    for (auto pe : *postfix_expressions) {
      n_assignments += pe->check_assignments_in_expr();
    }
    return n_assignments;
  }

  virtual void print(void);

  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct UnaryExpression : Expression {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit UnaryExpression(Expression * expr);
  virtual ~UnaryExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }

  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct IncUnaryExpr : UnaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  explicit IncUnaryExpr(Expression * expr);

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct DecUnaryExpr : UnaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  explicit DecUnaryExpr(Expression * expr);

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct UnaryOpExpr : UnaryExpression {
  /* Data Members */
  enum class Op {
    REFERENCE,
    DEREFERENCE,
    POSITIVE,
    NEGATIVE,
    BIT_NEGATION,
    LOG_NEGATION,
  } op;

  /* Constructors & Destructors */
  UnaryOpExpr(Expression * expr, Op op);

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return 0;
  }

  virtual void print(void);
};

struct TypeExpression : Expression {
  /* Data Members */
  TypeName * type;

  /* Constructors & Destructors */
  explicit TypeExpression(TypeName * type);
  virtual ~TypeExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return 0;
  }

  virtual void print(void);
};

struct SizeofExpr : UnaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  explicit SizeofExpr(Expression * expr);

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct BinaryExpression : Expression{
  /* Data Members */
  Expression * left;
  Expression * right;

  /* Constructors & Destructors */
  BinaryExpression(Expression * left, Expression * right);
  virtual ~BinaryExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr() {
    return left->check_assignments_in_expr() +
      right->check_assignments_in_expr();
  }

  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct CastExpression : Expression {
  /* Data Members */
  TypeName * type_name;
  Expression * expr;

  /* Constructors & Destructors */
  CastExpression(TypeName * type_name, Expression * expr);
  virtual ~CastExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr(void);
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
      CheckType>& fn_list);
};

struct MultExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    MULT,
    DIV,
    MOD,
  } op;

  /* Constructors & Destructors */
  MultExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct AddExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    ADD,
    SUB,
  } op;

  /* Constructors & Destructors */
  AddExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct ShiftExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    RIGHT,
    LEFT,
  } op;

  /* Constructors & Destructors */
  ShiftExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct RelationalExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    LT,
    LE,
    GE,
    GT,
  } op;

  /* Constructors & Destructors */
  RelationalExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
      CheckType>& fn_list);
};

struct EqualityExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    EQ,
    NEQ,
  } op;

  /* Constructors & Destructors */
  EqualityExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
      CheckType>& fn_list);
};

struct AndExpression : BinaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  AndExpression(Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct XorExpression : BinaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  XorExpression(Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct OrExpression : BinaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  OrExpression(Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct LogAndExpression : BinaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  LogAndExpression(Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct LogOrExpression : BinaryExpression {
  /* Data Members */

  /* Constructors & Destructors */
  LogOrExpression(Expression * left, Expression * right);

  /* AST Passes */
  virtual void print(void);
};

struct ConditionalExpression : Expression {
  /* Data Members */
  Expression * condition;
  Expression * left;
  Expression * right;

  /* Constructors & Destructors */
  ConditionalExpression(Expression * condition, Expression * left,
    Expression * right);

  virtual ~ConditionalExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr(void);
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct ComaExpression : Expression {
  /* Data Members */
  std::vector<Expression *> expressions;

  /* Constructors & Destructors */
  explicit ComaExpression(Expression * expr);
  virtual ~ComaExpression();

  /* AST Passes */
  virtual int check_assignments_in_expr(void);
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

struct AssignmentExpression : BinaryExpression {
  /* Data Members */
  enum class Op {
    ASSIGN,
    MUL_ASSIGN,
    DIV_ASSIGN,
    MOD_ASSIGN,
    ADD_ASSIGN,
    SUB_ASSIGN,
    LEFT_ASSIGN,
    RIGHT_ASSIGN,
    AND_ASSIGN,
    XOR_ASSIGN,
    OR_ASSIGN,
  } op;

  /* Constructors & Destructors */
  AssignmentExpression(Op op, Expression * left, Expression * right);

  /* AST Passes */
  virtual int check_assignments_in_expr(void);
  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string,
    CheckType>& fn_list);
};

#endif  // EXPRESSIONS_HPP_
