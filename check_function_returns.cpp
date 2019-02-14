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

#include <map>
#include <string>

#include "nodes.hpp"
#include "linter.hpp"
#include "error.hpp"

std::map<std::string, CheckType> functions_to_check {
  {"malloc", CheckType::ASSIGN},
  {"calloc", CheckType::ASSIGN},
  {"realloc", CheckType::ASSIGN},
  {"fopen", CheckType::COMPARE},
  {"fwrite", CheckType::COMPARE},
  {"fread", CheckType::COMPARE},
};

static void throw_missing_compare(Expression * expr) {
  auto post_exprs = dynamic_cast<PostfixExpressions *>(expr);
  auto primary_expr =
    dynamic_cast<PrimaryExpression *>((*post_exprs->postfix_expressions)[0]);
  error_list.emplace_back(Rule::R_9_A,
      "The return value of " + primary_expr->expr + "() must be checked",
      primary_expr->line-1);
}

static void throw_missing_assign(Expression * expr) {
  auto post_exprs = dynamic_cast<PostfixExpressions *>(expr);
  auto primary_expr =
    dynamic_cast<PrimaryExpression *>((*post_exprs->postfix_expressions)[0]);
  error_list.emplace_back(Rule::R_9_A,
      "The return value of " + primary_expr->expr + "() must be assigned",
      primary_expr->line-1);
}

/*
 * Helper method to wrap calls to check children with error throwing code
 */
void Expression::check_function_returns_child(
    const std::map<std::string, CheckType>& fn_list, Expression * expr) {
  switch (expr->check_function_returns(fn_list)) {
    case CheckType::COMPARE:
      throw_missing_compare(expr);
      break;
    case CheckType::ASSIGN:
      throw_missing_assign(expr);
      break;
    default:
      break;
  }
}

/*
 * If the expression is a function call, check that the function
 * being called is one of the functions that must be checked
 */
CheckType PostfixExpressions::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {

  // Check nested expressions
  // TODO(brian) ???

  // Check if the expression is a call
  if (postfix_expressions->size() >= 2) {
    // Check that expression is of the form
    // PrimaryExpression FunctionCall ...
    // foo               (args...)    ...
    auto * id = dynamic_cast<PrimaryExpression *>((*postfix_expressions)[0]);
    auto * call = dynamic_cast<FunctionCall *>((*postfix_expressions)[1]);
    if (id && call && fn_list.find(id->expr) != fn_list.end()) {
      return fn_list.find(id->expr)->second;
    }
  }

  return CheckType::NONE;
}

CheckType AssignmentExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  switch (op) {
    case Op::ASSIGN:
      // Just check the lhs of the assign, as the rhs is being assigned
      // properly so we don't throw errors here
      check_function_returns_child(fn_list, left);
      break;
    default:
      // Other assignment operations default to normal assignment
      // checking behavior
      BinaryExpression::check_function_returns(fn_list);
      break;
  }

  return CheckType::NONE;
}

CheckType EqualityExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  switch (left->check_function_returns(fn_list)) {
    case CheckType::ASSIGN:
      throw_missing_assign(left);
      break;
    default:
      break;
  }
  switch (right->check_function_returns(fn_list)) {
    case CheckType::ASSIGN:
      throw_missing_assign(right);
      break;
    default:
      break;
  }

  return CheckType::NONE;
}


CheckType RelationalExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  switch (left->check_function_returns(fn_list)) {
    case CheckType::ASSIGN:
      throw_missing_assign(right);
      break;
    default:
      break;
  }
  switch (right->check_function_returns(fn_list)) {
    case CheckType::ASSIGN:
      throw_missing_assign(right);
      break;
    default:
      break;
  }

  return CheckType::NONE;
}

/*
 * Generic Methods to traverse to child nodes in the tree. No special logic
 */

CheckType Expression::check_function_returns(
    [[maybe_unused]] const std::map<std::string, CheckType>& fn_list) {
  return CheckType::NONE;
}

CheckType ArrayAccess::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, expr);
  return CheckType::NONE;
}

CheckType FunctionCall::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  for (auto expr : *args) {
    check_function_returns_child(fn_list, expr);
  }
  return CheckType::NONE;
}

CheckType ComaExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  for (auto expr : expressions) {
    check_function_returns_child(fn_list, expr);
  }
  return CheckType::NONE;
}

CheckType ConditionalExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, condition);
  check_function_returns_child(fn_list, left);
  check_function_returns_child(fn_list, right);
  return CheckType::NONE;
}

CheckType CastExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, expr);
  return CheckType::NONE;
}

CheckType ParenExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, expr);
  return CheckType::NONE;
}


CheckType UnaryExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, expr);
  return CheckType::NONE;
}

CheckType BinaryExpression::check_function_returns(
    const std::map<std::string, CheckType>& fn_list) {
  check_function_returns_child(fn_list, left);
  check_function_returns_child(fn_list, right);
  return CheckType::NONE;
}
