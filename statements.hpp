#ifndef STATEMENTS_HPP
#define STATEMENTS_HPP

#include <string>
#include <vector>
#include <tuple>

#include "expressions.hpp"
#include "non_code.hpp"

enum class StatementType {
  CONSTANT_DEFINITION,
  VARIABLE_DECLARATION,
  OTHER,
};

// TODO remove
struct Statement {
  StatementType type;
  std::string name;
  Statement(StatementType type, std::string name = "") :
    type(type), name(name) {}
};

struct Statement_ {
  virtual ~Statement_() {}
  virtual void print(void) = 0;
  virtual void check_indents([[maybe_unused]] int current_level, [[maybe_unused]] int increase) {
    return;
  }
};

struct ExpressionStatement : Statement_ {
  Expression * expr;

  ExpressionStatement(Expression * expr) : expr(expr) {}

  virtual ~ExpressionStatement() {
    delete expr;
  }

  virtual void print(void);
};

struct LabeledStatement : Statement_ {
  Statement_ * nested_stmt;

  LabeledStatement(Statement_ * stmt) : nested_stmt(stmt) {}

  virtual ~LabeledStatement() {
    delete nested_stmt;
  }
};

struct GotoLabelStatement : LabeledStatement {
  std::string id;

  GotoLabelStatement(std::string id, Statement_ * stmt) :
    LabeledStatement(stmt), id(id) {}

  virtual void print(void);
};

struct CaseLabelStatement : LabeledStatement {
  Expression * expr;

  CaseLabelStatement(Expression * expr, Statement_ * stmt) :
    LabeledStatement(stmt), expr(expr) {}

  virtual ~CaseLabelStatement() {
    delete expr;
  }

  virtual void print(void);
};

struct DefaultLabelStatement : LabeledStatement {
  DefaultLabelStatement(Statement_ * stmt) : LabeledStatement(stmt) {}

  virtual void print(void);
};

struct GotoStatement : Statement_ {
  std::string id;

  GotoStatement(std::string id) : id(id) {}

  virtual void print(void);
};

struct JumpStatement : Statement_ {
  enum class Type {
    BREAK,
    CONTINUE,
  } type;

  JumpStatement(Type type) : type(type) {}

  virtual void print(void);
};

struct ReturnStatement : Statement_ {
  Expression * expr;

  ReturnStatement(Expression * expr) : expr(expr) {}

  virtual ~ReturnStatement() {
    delete expr;
  }

  virtual void print(void);
};

struct SelectionStatement : Statement_ {
  Expression * condition;

  SelectionStatement(Expression * condition) : condition(condition) {}

  virtual ~SelectionStatement() {
    delete condition;
  }
};

struct IfStatement : SelectionStatement {
  Statement_ * left;
  Statement_ * right;

  IfStatement(Expression * condition, Statement_ * left, Statement_ * right) :
    SelectionStatement(condition), left(left), right(right) {}

  virtual ~IfStatement() {
    delete left;
    delete right;
  }

  virtual void print(void);
  virtual void check_indents(int, int);
};

struct CaseStatement : SelectionStatement {
  Statement_ * body;

  CaseStatement(Expression * condition,  Statement_ * body) :
    SelectionStatement(condition), body(body) {}

  virtual ~CaseStatement() {
    delete body;
  }

  virtual void print(void);
};

struct IterationStatement : Statement_ {
  Expression * condition;
  Statement_ * body;

  IterationStatement(Expression * condition, Statement_ * body) :
    condition(condition), body(body) {}

  virtual ~IterationStatement() {
    delete condition;
    delete body;
  }
};

struct WhileStatement : IterationStatement {
  enum class Type {
    DO_WHILE,
    WHILE,
  } type;

  WhileStatement(Expression * condition, Statement_ * body, Type type) :
    IterationStatement(condition, body), type(type) {}

  virtual void print(void);
  virtual void check_indents(int, int);
};

struct ForStatement : IterationStatement {
  Statement_ * initialization;
  Expression * increment;

  ForStatement(Statement_ * initialization, Expression * condition,
    Expression * increment, Statement_ * body) :
    IterationStatement(condition, body), initialization(initialization),
    increment(increment) {}

  virtual ~ForStatement() {
    delete initialization;
    delete increment;
  }

  virtual void print(void);
  virtual void check_indents(int, int);
};

struct CompoundStatement : Statement_ {
  std::vector<Statement_ *> *statements;
  std::vector<NonCode *> *non_codes;

  CompoundStatement(std::tuple<std::vector<Statement_ *> *, std::vector<NonCode *> *> *vecs) {
    this->statements = std::get<0>(*vecs);
    this->non_codes = std::get<1>(*vecs);
  }

  virtual ~CompoundStatement() {
    for (auto stmt : *statements) {
      delete stmt;
    }
    delete statements;

    for (auto nc : *non_codes) {
      delete nc;
    }
    delete non_codes;
  }

  virtual void print(void);
  virtual void check_indents(int, int);
};

#endif // STATEMENTS_HPP
