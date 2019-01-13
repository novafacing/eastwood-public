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
      "The return value of " + primary_expr->expr + "() must be checked");
}

static void throw_missing_assign(Expression * expr) {
  auto post_exprs = dynamic_cast<PostfixExpressions *>(expr);
  auto primary_expr =
    dynamic_cast<PrimaryExpression *>((*post_exprs->postfix_expressions)[0]);
  error_list.emplace_back(Rule::R_9_A,
      "The return value of " + primary_expr->expr + "() must be assigned");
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
  // TODO 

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
    const std::map<std::string, CheckType>& fn_list) {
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
