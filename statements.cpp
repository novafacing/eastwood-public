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

#include "statements.hpp"

/* C++ System */
#include <string>
#include <tuple>
#include <vector>

/**************************************
 * Statement
 **************************************
 */
Statement_::~Statement_() {}

void Statement_::check_indents([[maybe_unused]] int current_level,
  [[maybe_unused]] int increase) {
  return;
}

/**************************************
 * ExpressionStatement
 **************************************
 */
ExpressionStatement::ExpressionStatement(Expression * expr) :
  expr(expr) {}

ExpressionStatement::~ExpressionStatement() {
  delete expr;
}

/**************************************
 * LabeledStatement
 **************************************
 */
LabeledStatement::LabeledStatement(Statement_ * stmt) :
  nested_stmt(stmt) {}

LabeledStatement::~LabeledStatement() {
  delete nested_stmt;
}

/**************************************
 * GotoLabelStatement
 **************************************
 */
GotoLabelStatement::GotoLabelStatement(std::string id, Statement_ * stmt) :
  LabeledStatement(stmt), id(id) {}

/**************************************
 * CaseLabelStatement
 **************************************
 */
CaseLabelStatement::CaseLabelStatement(Expression * expr, Statement_ * stmt,
  NonCode * last_noncode) :
  LabeledStatement(stmt), expr(expr), last_noncode(last_noncode) {}

CaseLabelStatement::~CaseLabelStatement() {
  delete expr;
}

/**************************************
 * DefaultLabelStatement
 **************************************
 */
DefaultLabelStatement::DefaultLabelStatement(Statement_ * stmt) :
  LabeledStatement(stmt) {}

/**************************************
 * GotoStatement
 **************************************
 */
GotoStatement::GotoStatement(std::string id) :
  id(id) {}

/**************************************
 * JumpStatement
 **************************************
 */
JumpStatement::JumpStatement(Type type) :
  type(type) {}

/**************************************
 * ReturnStatement
 **************************************
 */
ReturnStatement::ReturnStatement(Expression * expr) :
  expr(expr) {}

ReturnStatement::~ReturnStatement() {}

/**************************************
 * SelectionStatement
 **************************************
 */
SelectionStatement::SelectionStatement(Expression * condition) :
  condition(condition) {}

SelectionStatement::~SelectionStatement() {}

/**************************************
 * IfStatement
 **************************************
 */
IfStatement::IfStatement(Expression * condition, Statement_ * left,
  Statement_ * right, NonCode * last_noncode) :
  SelectionStatement(condition), left(left), right(right),
  last_noncode(last_noncode) {}

IfStatement::~IfStatement() {
  delete left;
  delete right;
}

/**************************************
 * CaseStatement
 **************************************
 */
CaseStatement::CaseStatement(Expression * condition,  Statement_ * body) :
  SelectionStatement(condition), body(body) {}

CaseStatement::~CaseStatement() {
  delete body;
}

/**************************************
 * IterationStatement
 **************************************
 */
IterationStatement::IterationStatement(Expression * condition,
  Statement_ * body, NonCode * last_noncode) :
  condition(condition), body(body), last_noncode(last_noncode) {}

IterationStatement::~IterationStatement() {
  delete condition;
  delete body;
}

/**************************************
 * WhileStatement
 **************************************
 */
WhileStatement::WhileStatement(Expression * condition, Statement_ * body,
  Type type, NonCode * last_noncode) :
  IterationStatement(condition, body, last_noncode), type(type) {}

/**************************************
 * ForStatement
 **************************************
 */
ForStatement::ForStatement(Statement_ * initialization, Expression * condition,
  Expression * increment, Statement_ * body, NonCode * last_noncode) :
  IterationStatement(condition, body, last_noncode),
  initialization(initialization), increment(increment) {}

ForStatement::~ForStatement() {
  delete initialization;
  delete increment;
}

/**************************************
 * CompoundStatement
 **************************************
 */
CompoundStatement::CompoundStatement(std::tuple<std::vector<Statement_ *> *,
  std::vector<NonCode *> *> *vecs) :
  statements(std::get<0>(*vecs)), non_codes(std::get<1>(*vecs)) {}

CompoundStatement::~CompoundStatement() {
  for (auto stmt : *statements) {
    delete stmt;
  }
  delete statements;

  for (auto nc : *non_codes) {
    delete nc;
  }
  delete non_codes;
}
