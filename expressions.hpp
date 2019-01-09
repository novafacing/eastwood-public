#ifndef EXPRESSIONS_HPP
#define EXPRESSIONS_HPP

#include <iostream>
#include <string>
#include <vector>

struct Expression;

#include "declarators.hpp"

struct Expression {
  virtual void print(void) {
  }
  virtual int check_assignments_in_expr(void) = 0;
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

  virtual void print(void) {
    std::cout << expr;
  }

  int check_assignments_in_expr(void) {
    return 0;
  }
};

struct ParenExpression : Expression {
  Expression * expr;
  ParenExpression(Expression * expr) : expr(expr) {}
  int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }
};

struct PostfixExpression : Expression {
  Expression * expr;
  PostfixExpression(Expression * expr) : expr(expr) {}
  virtual int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }

};

struct StructInitExpr : PostfixExpression {
  TypeName * name;
  InitializerList * initializer_list;

  StructInitExpr(TypeName * name, InitializerList * initializer_list) :
    PostfixExpression(NULL), name(name),
    initializer_list(initializer_list) {}
};

struct FunctionCall : PostfixExpression {
  std::vector<Expression *> * args;
  FunctionCall(Expression * expr, std::vector<Expression *> * args) :
    PostfixExpression(expr), args(args) {}

  virtual int check_assignments_in_expr() {
    int child_assignments = expr->check_assignments_in_expr();
    for (auto exp : *args) {
      child_assignments += exp->check_assignments_in_expr();
    }

    return child_assignments;
  }
};

struct ArrayAccess : PostfixExpression {
  ArrayAccess(Expression * expr) : PostfixExpression(expr) {}
};

struct StructAccess : PostfixExpression {
  std::string field;
  bool pointer;
  StructAccess(Expression * expr, std::string field, bool pointer) :
    PostfixExpression(expr), field(field), pointer(pointer) {}
};

struct IncPostfixExpr : PostfixExpression {
  IncPostfixExpr(Expression * expr) : PostfixExpression(expr) {}
  virtual int check_assignments_in_expr(void) {
    return 1 + expr->check_assignments_in_expr();
  }
};

struct DecPostfixExpr : PostfixExpression {
  DecPostfixExpr(Expression * expr) : PostfixExpression(expr) {}
  virtual int check_assignments_in_expr(void) {
    return 1 + expr->check_assignments_in_expr();
  }
};

struct UnaryExpression : Expression {
  Expression * expr;
  UnaryExpression(Expression * expr) : expr(expr) {}

  virtual int check_assignments_in_expr(void) {
    return expr->check_assignments_in_expr();
  }
};

struct IncUnaryExpr : UnaryExpression {
  IncUnaryExpr(Expression * expr) : UnaryExpression(expr) {}
  
  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }
};

struct DecUnaryExpr : UnaryExpression {
  DecUnaryExpr(Expression * expr) : UnaryExpression(expr) {}

  virtual int check_assignments_in_expr() {
    return 1 + expr->check_assignments_in_expr();
  }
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
};

struct TypeExpression : Expression {
  std::string * type;
  TypeExpression(std::string * type) : type(type) {}

  virtual int check_assignments_in_expr() {
    return 0;
  }
};

struct SizeofExpr : UnaryExpression {
  SizeofExpr(Expression * expr) : UnaryExpression(expr) {}

  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }
};

struct BinaryExpression : Expression{
  Expression * left;
  Expression * right;
  BinaryExpression(Expression * left, Expression * right) : left(left),
    right(right) {}

  virtual void print(void) {
    left->print();
    std::cout << " + ";
    right->print();
  }

  virtual int check_assignments_in_expr() {
    return left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }
};

struct CastExpression : Expression {
  Expression * expr;
  CastExpression(Expression * expr) : expr(expr) {}

  virtual int check_assignments_in_expr() {
    return expr->check_assignments_in_expr();
  }
};

struct MultExpression : BinaryExpression {
  enum class Op {
    MULT,
    DIV,
    MOD,
  } op;
  MultExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}
};

struct AddExpression : BinaryExpression {
  enum class Op {
    ADD,
    SUB,
  } op;
  AddExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}
};

struct ShiftExpression : BinaryExpression {
  enum class Op {
    RIGHT,
    LEFT,
  } op;
  ShiftExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}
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
};

struct EqualityExpression : BinaryExpression {
  enum class Op {
    EQ,
    NEQ,
  } op;
  EqualityExpression(Op op, Expression * left, Expression * right) :
    BinaryExpression(left, right), op(op) {}
};

struct AndExpression : BinaryExpression {
  AndExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}
};

struct XorExpression : BinaryExpression {
  XorExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}
};

struct OrExpression : BinaryExpression {
  OrExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}
};

struct LogAndExpression : BinaryExpression {
  LogAndExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}
};

struct LogOrExpression : BinaryExpression {
  LogOrExpression(Expression * left, Expression * right) :
    BinaryExpression(left, right) {}
};

struct ConditionalExpression : Expression {
  Expression * condition;
  Expression * left;
  Expression * right;
  ConditionalExpression(Expression * condition, Expression * left,
    Expression * right) : condition(condition), left(left), right(right) {}

  virtual int check_assignments_in_expr(void) {
    return left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }
};

struct ComaExpression : Expression {
  std::vector<Expression *> expressions;
  ComaExpression(Expression * expr) {
    expressions.push_back(expr);
  }

  virtual void print(void) {
    expressions[0]->print();
    for (std::size_t i = 1; i < expressions.size(); i++) {
      std::cout << ", ";
      expressions[i]->print();
    }
  }

  virtual int check_assignments_in_expr(void) {
    int num_child_expressions = 0;

    for (auto exp : expressions) {
      num_child_expressions += exp->check_assignments_in_expr();
    }

    return num_child_expressions;
  }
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

  virtual void print(void) {
    left->print();
    std::cout << " = ";
    right->print();
  }

  virtual int check_assignments_in_expr(void) {
    return 1 + left->check_assignments_in_expr() + right->check_assignments_in_expr();
  }
};

#endif // EXPRESSIONS_HPP
