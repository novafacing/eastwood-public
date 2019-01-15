#ifndef EXPRESSIONS_HPP
#define EXPRESSIONS_HPP

#include <map>
#include <iostream>
#include <string>
#include <vector>

struct Expression;

#include "declarators.hpp"
#include "check_function_returns.hpp"

struct Expression {
  virtual ~Expression() {}

  virtual void print(void) = 0;
  virtual int check_assignments_in_expr(void) = 0;
  virtual CheckType check_function_returns(
    const std::map<std::string, CheckType>& fn_list);
  static void check_function_returns_child(
    const std::map<std::string, CheckType>& fn_list, Expression * expr);
};

struct PrimaryExpression : Expression {
  enum class Type {
    ID,
    CONSTANT,
    STRING,
    PAREN,
    GENERIC,
  } type;
  std::string expr;

  PrimaryExpression(Type type, std::string expr) : type(type), expr(expr) {}

  // Default destructable

  int check_assignments_in_expr(void) {
    return 0;
  }

  virtual void print(void);
};

struct ParenExpression : Expression {
  Expression * expr;

  ParenExpression(Expression * expr) : expr(expr) {}
  virtual ~ParenExpression() {
    delete expr;
  }

  int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct PostfixExpression : Expression {
  virtual ~PostfixExpression() {
    return;
  }
  virtual int check_assignments_in_expr() {
    return 0;
  }
};

struct StructInitExpr : PostfixExpression {
  TypeName * name;
  InitializerList * initializer_list;

  StructInitExpr(TypeName * name, InitializerList * initializer_list) :
    name(name), initializer_list(initializer_list) {}

  virtual ~StructInitExpr() {
    delete name;
    // TODO (brian) maybe delete all members of the list?
    delete initializer_list;
  }

  virtual void print(void);
};

struct FunctionCall : PostfixExpression {
  std::vector<Expression *> * args;

  FunctionCall(std::vector<Expression *> * args) : args(args) {}

  virtual ~FunctionCall() {
    for (auto arg : *args) {
      delete arg;
    }
    delete args;
  }

  virtual int check_assignments_in_expr() {
    int child_assignments = 0;
    for (auto exp : *args) {
      child_assignments += exp->check_assignments_in_expr();
    }
    return child_assignments;
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct ArrayAccess : PostfixExpression {
  Expression * expr;

  ArrayAccess(Expression * expr) : expr(expr) {}

  virtual ~ArrayAccess() {
    delete expr;
  }

  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct StructAccess : PostfixExpression {
  std::string field;
  bool pointer;

  // Default destructable

  StructAccess(std::string field, bool pointer) :
    field(field), pointer(pointer) {}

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
  std::vector<Expression *> * postfix_expressions;

  PostfixExpressions() : postfix_expressions(new std::vector<Expression *>()) {}

  virtual ~PostfixExpressions() {
    for(auto expr : *postfix_expressions) {
      delete expr;
    }
    delete postfix_expressions;
  }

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

  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct UnaryExpression : Expression {
  Expression * expr;

  UnaryExpression(Expression * expr) : expr(expr) {}

  virtual ~UnaryExpression() {
    delete expr;
  }

  virtual int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }

  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct IncUnaryExpr : UnaryExpression {
  IncUnaryExpr(Expression * expr) : UnaryExpression(expr) {}

  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct DecUnaryExpr : UnaryExpression {
  DecUnaryExpr(Expression * expr) : UnaryExpression(expr) {}

  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct UnaryOpExpr : UnaryExpression {
  enum class Op {
    REFERENCE,
    DEREFERENCE,
    POSITIVE,
    NEGATIVE,
    BIT_NEGATION,
    LOG_NEGATION,
  } op;
  UnaryOpExpr(Expression * expr, Op op) : UnaryExpression(expr), op(op) {}

  virtual int check_assignments_in_expr() {
    return 0;
  }

  virtual void print(void);
};

struct TypeExpression : Expression {
  TypeName * type;

  TypeExpression(TypeName * type) : type(type) {}

  virtual ~TypeExpression() {
    delete type;
  }

  virtual int check_assignments_in_expr() {
    return 0;
  }

  virtual void print(void);
};

struct SizeofExpr : UnaryExpression {
  SizeofExpr(Expression * expr) : UnaryExpression(expr) {}

  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
};

struct BinaryExpression : Expression{
  Expression * left;
  Expression * right;

  BinaryExpression(Expression * left, Expression * right) : left(left),
    right(right) {}

  virtual ~BinaryExpression() {
    delete left;
    delete right;
  }

  virtual int check_assignments_in_expr() {
    return left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }

  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct CastExpression : Expression {
  TypeName * type_name;
  Expression * expr;

  CastExpression(TypeName * type_name, Expression * expr) :
    type_name(type_name), expr(expr) {}

  virtual ~CastExpression() {
    delete type_name;
    delete expr;
  }

  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct MultExpression : BinaryExpression {
  enum class Op {
    MULT,
    DIV,
    MOD,
  } op;

  MultExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual void print(void);
};

struct AddExpression : BinaryExpression {
  enum class Op {
    ADD,
    SUB,
  } op;

  AddExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual void print(void);
};

struct ShiftExpression : BinaryExpression {
  enum class Op {
    RIGHT,
    LEFT,
  } op;

  ShiftExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual void print(void);
};

struct RelationalExpression : BinaryExpression {
  enum class Op {
    LT,
    LE,
    GE,
    GT,
  } op;

  RelationalExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct EqualityExpression : BinaryExpression {
  enum class Op {
    EQ,
    NEQ,
  } op;

  EqualityExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct AndExpression : BinaryExpression {
  AndExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}

  virtual void print(void);
};

struct XorExpression : BinaryExpression {
  XorExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}

  virtual void print(void);
};

struct OrExpression : BinaryExpression {
  OrExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}

  virtual void print(void);
};

struct LogAndExpression : BinaryExpression {
  LogAndExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}

  virtual void print(void);
};

struct LogOrExpression : BinaryExpression {
  LogOrExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}

  virtual void print(void);
};

struct ConditionalExpression : Expression {
  Expression * condition;
  Expression * left;
  Expression * right;

  ConditionalExpression(Expression * condition, Expression * left,
    Expression * right) : condition(condition), left(left), right(right) {}

  virtual ~ConditionalExpression() {
    delete condition;
    delete left;
    delete right;
  }

  virtual int check_assignments_in_expr(void) {
    return left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct ComaExpression : Expression {
  std::vector<Expression *> expressions;

  ComaExpression(Expression * expr) {
    expressions.push_back(expr);
  }

  virtual ~ComaExpression() {
    for (auto expr : expressions) {
      delete expr;
    }
  }

  virtual int check_assignments_in_expr(void) {
    int num_child_expressions = 0;

    for (auto exp : expressions) {
      num_child_expressions += exp->check_assignments_in_expr();
    }

    return num_child_expressions;
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

struct AssignmentExpression : BinaryExpression {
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

  AssignmentExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}

  virtual int check_assignments_in_expr(void) {
    return 1 + left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }

  virtual void print(void);
  virtual CheckType check_function_returns(const std::map<std::string, CheckType>& fn_list);
};

#endif // EXPRESSIONS_HPP
