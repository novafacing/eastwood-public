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

#include "expressions.hpp"

/* C++ System */
#include <string>
#include <vector>

/**************************************
 * PrimaryExpression
 **************************************
 */
PrimaryExpression::PrimaryExpression(Type type, std::string expr,
  std::size_t line) :
  type(type), expr(expr), line(line) {}

int PrimaryExpression::check_assignments_in_expr(void) {
  return 0;
}

/**************************************
 * ParenExpression
 **************************************
 */
ParenExpression::ParenExpression(Expression * expr) :
  expr(expr) {}
ParenExpression::~ParenExpression() {
  delete expr;
}

/**************************************
 * PostfixExpression
 **************************************
 */
PostfixExpression::~PostfixExpression() {
  return;
}

/**************************************
 * StructInitExpr
 **************************************
 */
StructInitExpr::StructInitExpr(TypeName * name,
  InitializerList * initializer_list) :
  name(name), initializer_list(initializer_list) {}

StructInitExpr::~StructInitExpr() {
  delete name;
  // TODO(brian) maybe delete all members of the list?
  delete initializer_list;
}

/**************************************
 * FunctionCall
 **************************************
 */
FunctionCall::FunctionCall(std::vector<Expression *> * args) :
  args(args) {}

FunctionCall::~FunctionCall() {
  for (auto arg : *args) {
    delete arg;
  }
  delete args;
}

/**************************************
 * ArrayAccess
 **************************************
 */
ArrayAccess::ArrayAccess(Expression * expr) :
  expr(expr) {}

ArrayAccess::~ArrayAccess() {
  delete expr;
}

/**************************************
 * StructAccess
 **************************************
 */
StructAccess::StructAccess(std::string field, bool pointer) :
  field(field), pointer(pointer) {}

/**************************************
 * IncPostfixExpr
 **************************************
 */

  /* empty */

/**************************************
 * IncPostfixExpr
 **************************************
 */

  /* empty */

/**************************************
 * PostfixExpressions
 **************************************
 */
PostfixExpressions::PostfixExpressions() :
  postfix_expressions(new std::vector<Expression *>()) {}

PostfixExpressions::~PostfixExpressions() {
  for (auto expr : *postfix_expressions) {
    delete expr;
  }
  delete postfix_expressions;
}

/**************************************
 * UnaryExpressions
 **************************************
 */
UnaryExpression::UnaryExpression(Expression * expr) :
  expr(expr) {}

UnaryExpression::~UnaryExpression() {
  delete expr;
}

/**************************************
 * IncUnaryExpr
 **************************************
 */
IncUnaryExpr::IncUnaryExpr(Expression * expr) :
  UnaryExpression(expr) {}

/**************************************
 * DecUnaryExpr
 **************************************
 */
DecUnaryExpr::DecUnaryExpr(Expression * expr) :
  UnaryExpression(expr) {}

/**************************************
 * UnaryOpExpr
 **************************************
 */
UnaryOpExpr::UnaryOpExpr(Expression * expr, Op op) :
  UnaryExpression(expr), op(op) {}

/**************************************
 * TypeExpression
 **************************************
 */
TypeExpression::TypeExpression(TypeName * type) :
  type(type) {}

  TypeExpression::~TypeExpression() {
  delete type;
}

/**************************************
 * SizeofExpr
 **************************************
 */
SizeofExpr::SizeofExpr(Expression * expr) :
  UnaryExpression(expr) {}

/**************************************
 * BinaryExpression
 **************************************
 */
BinaryExpression::BinaryExpression(Expression * left, Expression * right) :
  left(left), right(right) {}

    BinaryExpression::~BinaryExpression() {
  delete left;
  delete right;
}

/**************************************
 * CastExpression
 **************************************
 */
CastExpression::CastExpression(TypeName * type_name, Expression * expr) :
  type_name(type_name), expr(expr) {}

CastExpression::~CastExpression() {
  delete type_name;
  delete expr;
}

int CastExpression::check_assignments_in_expr(void) {
  return expr->check_assignments_in_expr();
}

/**************************************
 * MultExpression
 **************************************
 */
MultExpression::MultExpression(Op op, Expression * left, Expression * right) :
  BinaryExpression(left, right), op(op) {}

/**************************************
 * AddExpression
 **************************************
 */
AddExpression::AddExpression(Op op, Expression * left, Expression * right) :
  BinaryExpression(left, right), op(op) {}

/**************************************
 * ShiftExpression
 **************************************
 */
ShiftExpression::ShiftExpression(Op op, Expression * left, Expression * right) :
  BinaryExpression(left, right), op(op) {}

/**************************************
 * RelationalExpression
 **************************************
 */
RelationalExpression::RelationalExpression(
    Op op, Expression * left, Expression * right) :
  BinaryExpression(left, right), op(op) {}

/**************************************
 * EqualityExpression
 **************************************
 */
EqualityExpression::EqualityExpression(
    Op op, Expression * left, Expression * right) :
  BinaryExpression(left, right), op(op) {}

/**************************************
 * AndExpression
 **************************************
 */
AndExpression::AndExpression(Expression * left, Expression * right) :
  BinaryExpression(left, right) {}

/**************************************
 * XorExpression
 **************************************
 */
XorExpression::XorExpression(Expression * left, Expression * right) :
  BinaryExpression(left, right) {}

/**************************************
 * OrExpression
 **************************************
 */
OrExpression::OrExpression(Expression * left, Expression * right) :
  BinaryExpression(left, right) {}

/**************************************
 * LogAndExpression
 **************************************
 */
LogAndExpression::LogAndExpression(Expression * left, Expression * right) :
  BinaryExpression(left, right) {}

/**************************************
 * LogOrExpression
 **************************************
 */
  LogOrExpression::LogOrExpression(Expression * left, Expression * right) :
  BinaryExpression(left, right) {}

/**************************************
 * ConditionalExpression
 **************************************
 */
ConditionalExpression::ConditionalExpression(Expression * condition,
  Expression * left,
  Expression * right) :
  condition(condition), left(left), right(right) {}

ConditionalExpression::~ConditionalExpression() {
  delete condition;
  delete left;
  delete right;
}

int ConditionalExpression::check_assignments_in_expr(void) {
  return left->check_assignments_in_expr() + right->check_assignments_in_expr();
}

/**************************************
 * CommaExpression
 **************************************
 */
ComaExpression::ComaExpression(Expression * expr) {
  expressions.push_back(expr);
}

ComaExpression::~ComaExpression() {
  for (auto expr : expressions) {
    delete expr;
  }
}

int ComaExpression::check_assignments_in_expr(void) {
  int num_child_expressions = 0;

  for (auto exp : expressions) {
    num_child_expressions += exp->check_assignments_in_expr();
  }

  return num_child_expressions;
}

/**************************************
 * AssignmentExpression
 **************************************
 */
AssignmentExpression::AssignmentExpression(Op op, Expression * left,
    Expression * right) :
  BinaryExpression(left, right), op(op) {}

int AssignmentExpression::check_assignments_in_expr(void) {
  return 1 + left->check_assignments_in_expr() +
    right->check_assignments_in_expr();
}
