#ifndef NODES_HPP
#define NODES_HPP

#include <string>
#include <iostream>
#include <experimental/filesystem>
#include <cstring>
#include <variant>

namespace fs = std::experimental::filesystem;

extern int yylineno;

struct NonCode {
  enum class Type {
    SPACE,
    TAB,
    NEWLINE,
    ML_COMMENT,
    SL_COMMENT,
  } type;

  std::uint64_t level = 0;
  std::vector<Type> non_code_list;
  std::vector<std::string> comments;

  bool contains_tabs = false;
  bool contains_spaces = false;
  bool contains_newlines = false;
  bool contains_comments = false;

  inline void add(bool is_space) {
    if (is_space) {
      contains_spaces = true;
    } else {
      contains_tabs = true;
    }
    level++;
  }

  inline void add(Type nc_type, std::string comment = "") {
    non_code_list.push_back(nc_type);
    switch (nc_type) {
      case Type::SPACE:
        contains_spaces = true;
        level++;
        break;
      case Type::TAB:
        contains_tabs = true;
        break;
      case Type::NEWLINE:
        contains_newlines = true;
        break;
      case Type::ML_COMMENT:
        comment = "/*" + comment;
        [[fallthrough]];
      case Type::SL_COMMENT:
        contains_comments = true;
        comments.push_back(comment);
        break;
    }
  }

  inline bool single_space(void) {
    return 1 == level && !contains_tabs &&
      !contains_newlines && !contains_comments;
  }

  inline bool empty_line(void) {
    return !contains_tabs && !contains_spaces && !contains_comments &&
      non_code_list.size() == 2;
  }

  inline bool padded_both(void) {
    return non_code_list.size() == 5 &&
      non_code_list[0] == Type::NEWLINE &&
      non_code_list[1] == Type::NEWLINE &&
      non_code_list[2] == Type::ML_COMMENT &&
      non_code_list[3] == Type::NEWLINE &&
      non_code_list[4] == Type::NEWLINE;
  }

  inline bool padded_below(void) {
    return non_code_list.size() == 3 &&
      non_code_list[0] == Type::ML_COMMENT &&
      non_code_list[1] == Type::NEWLINE &&
      non_code_list[2] == Type::NEWLINE;
  }
};

struct Include {
  bool local;
  fs::path file;
  std::uint64_t line;
  Include(bool local, char * file_name, std::uint64_t line) : local(local), line(line){
    file_name[strlen(file_name)-1] = '\0';
    file_name++;

    file = fs::path(file_name);
  }
  Include(bool local, fs::path file) : local(local), file(file) {}
};

enum class DefineType {
  DEFINE,
  IFNDEF,
  IFDEF,
  UNDEF,
  ENDIF,
};

struct Printable {
  virtual void print(void) const = 0;
};

struct Define {
  DefineType type;
  std::string identifier;
  std::uint64_t line;
  Define(DefineType type,std::string identifier, std::uint64_t line) :
    type(type), identifier(identifier), line(line) {}
};

/*
struct Type {
  bool is_alias;
  Type(bool is_alias = false) : is_alias(is_alias) {}
};
*/

enum class StatementType {
  CONSTANT_DEFINITION,
  VARIABLE_DECLARATION,
  OTHER,
};

struct Statement {
  StatementType type;
  std::string name;
  Statement(StatementType type, std::string name = "") :
    type(type), name(name) {}
};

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
  StructInitExpr(void) : PostfixExpression(NULL) {}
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

struct DeclarationSpecifier {
  enum class SpecType {
    STORAGE_CLASS,
    TYPE_SPECIFIER,
    TYPE_QUALIFIER,
    FUNCTION_SPECIFIER,
    ALIGNMENT_SPECIFIER,
  };

  enum class Spec {
    /* Storage Class */
    TYPEDEF,
    EXTERN,
    STATIC,
    THREAD_LOCAL,
    AUTO,
    REGISTER,

    /* Type Spec */
    VOID,
    CHAR,
    SHORT,
    INT,
    LONG,
    FLOAT,
    DOUBLE,
    SIGNED,
    UNSIGNED,
    BOOL,
    COMPLEX,
    IMAGINARY,
    USER_DEFINED,

    /* Type Qual */
    CONST,
    RESTRICT,
    VOLATILE,
    ATOMIC,

    /* Function Spec */
    INLINE,
    NORETURN,

    /* Alignment Spec */
    ALIGNAS,
  };

  Spec spec;

  SpecType get_spec_group(void) {
    switch (spec) {
      case Spec::TYPEDEF:
      case Spec::EXTERN:
      case Spec::STATIC:
      case Spec::THREAD_LOCAL:
      case Spec::AUTO:
      case Spec::REGISTER:
        return SpecType::STORAGE_CLASS;

      case Spec::VOID:
      case Spec::CHAR:
      case Spec::SHORT:
      case Spec::INT:
      case Spec::LONG:
      case Spec::FLOAT:
      case Spec::DOUBLE:
      case Spec::SIGNED:
      case Spec::UNSIGNED:
      case Spec::BOOL:
      case Spec::COMPLEX:
      case Spec::IMAGINARY:
      case Spec::USER_DEFINED:
        return SpecType::TYPE_SPECIFIER;

      case Spec::CONST:
      case Spec::RESTRICT:
      case Spec::VOLATILE:
      case Spec::ATOMIC:
        return SpecType::TYPE_QUALIFIER;

      case Spec::INLINE:
      case Spec::NORETURN:
        return SpecType::FUNCTION_SPECIFIER;

      case Spec::ALIGNAS:
        return SpecType::ALIGNMENT_SPECIFIER;
    }
  }

  DeclarationSpecifier(Spec spec) : spec(spec) {}
};

struct Statement_ {
};

struct ExpressionStatement : Statement_ {
  Expression * expr;
  ExpressionStatement(Expression * expr) : expr(expr) {}
};

struct LabeledStatement : Statement_ {
  Statement_ * nested_stmt;
  LabeledStatement(Statement_ * stmt) : nested_stmt(stmt) {}
};

struct GotoLabelStatement : LabeledStatement {
  std::string id;
  GotoLabelStatement(std::string id, Statement_ * stmt) :
    LabeledStatement(stmt), id(id) {}
};

struct CaseLabelStatement : LabeledStatement {
  Expression * expr;
  CaseLabelStatement(Expression * expr, Statement_ * stmt) :
    LabeledStatement(stmt), expr(expr) {}
};

struct DefaultLabelStatement : LabeledStatement {
  DefaultLabelStatement(Statement_ * stmt) : LabeledStatement(stmt) {}
};

struct GotoStatement : Statement_ {
  std::string id;
  GotoStatement(std::string id) : id(id) {}
};

struct JumpStatement : Statement_ {
  enum class Type {
    BREAK,
    CONTINUE,
  } type;
  JumpStatement(Type type) : type(type) {}
};

struct ReturnStatement : Statement_ {
  Expression * expr;
  ReturnStatement(Expression * expr) : expr(expr) {}
};

struct SelectionStatement : Statement_ {
  Expression * condition;
  SelectionStatement(Expression * condition) : condition(condition) {}
};

struct IfStatement : SelectionStatement {
  Statement_ * left;
  Statement_ * right;
  IfStatement(Expression * condition, Statement_ * left, Statement_ * right) :
    SelectionStatement(condition), left(left), right(right) {}
};

struct CaseStatement : SelectionStatement {
  Statement_ * body;
  CaseStatement(Expression * condition,  Statement_ * body) :
    SelectionStatement(condition), body(body) {}
};

struct IterationStatement : Statement_ {
  Expression * condition;
  Statement_ * body;
  IterationStatement(Expression * condition, Statement_ * body) :
    condition(condition), body(body) {}
};

struct WhileStatement : IterationStatement {
  enum class Type {
    DO_WHILE,
    WHILE,
  } type;
  WhileStatement(Expression * condition, Statement_ * body, Type type) :
    IterationStatement(condition, body), type(type) {}
};

struct ForStatement : IterationStatement {
  Statement_ * initialization;
  Expression * increment;
  ForStatement(Statement_ * initialization, Expression * condition,
    Expression * increment, Statement_ * body) :
    IterationStatement(condition, body), initialization(initialization),
    increment(increment) {}
};

struct CompoundStatement : Statement_ {
  std::vector<Statement_ *> * statements;
  CompoundStatement(std::vector<Statement_ *> * statements) :
    statements(statements) {}
};

struct Pointer {
  std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers;
  Pointer(std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers) :
    qualifiers(qualifiers) {}
};

struct PostfixDeclarator {
  virtual ~PostfixDeclarator() {}
};

struct ArrayDeclarator : PostfixDeclarator {
  bool is_static;
  std::vector<DeclarationSpecifier *> * type_qual_list;
  Expression * assignment;

  ArrayDeclarator(bool is_static,
                  std::vector<DeclarationSpecifier *> * type_qual_list,
                  Expression * assignment) : is_static(is_static),
    type_qual_list(type_qual_list), assignment(assignment) { }
};

struct IdentifierDeclarator : PostfixDeclarator {
  std::string name;
  IdentifierDeclarator(std::string name) : name(name) {}
};

struct Declarator {
  std::vector<PostfixDeclarator *> * postfix_declarators;
  Pointer * pointer;
  std::string name;
  bool abstract;

  Declarator(std::vector<PostfixDeclarator *> * postfix_declarators,
  Pointer * pointer) : postfix_declarators(postfix_declarators), pointer(pointer)
  {
    PostfixDeclarator * decl = postfix_declarators->front();
    auto id = dynamic_cast<IdentifierDeclarator *>(decl);
    if (id != NULL) {
      name = id->name;
      abstract = false;
    } else {
      abstract = true;
    }
  }
};

struct FunctionPointerDeclarator : PostfixDeclarator {
  Declarator * declarator;

  FunctionPointerDeclarator(Declarator * declarator) : declarator(declarator) {}
};

struct TypeName {
  std::vector<DeclarationSpecifier *> * spec_qual_list;
  Declarator * abstract_decl;

  TypeName(std::vector<DeclarationSpecifier *> * spec_qual_list,
    Declarator * abstract_decl) : spec_qual_list(spec_qual_list),
    abstract_decl(abstract_decl) {}
};

struct ParameterDeclaration {
  std::vector<DeclarationSpecifier *> * declaration_specifiers;
  Declarator * declarator;

  ParameterDeclaration(
      std::vector<DeclarationSpecifier *> * declaration_specifiers,
      Declarator * declarator) :
    declaration_specifiers(declaration_specifiers), declarator(declarator) {}
};

struct FunctionParamDeclarator : PostfixDeclarator {
  std::vector<ParameterDeclaration *> * param_list;
  FunctionParamDeclarator(std::vector<ParameterDeclaration *> * param_list) :
    param_list(param_list) {}
  FunctionParamDeclarator() : param_list(new std::vector<ParameterDeclaration *>) {}
};

struct ExternalDeclaration : Printable {
//  std::size_t line;
// ExternalDeclaration(std::size_t line) {
//
//  }
  virtual void print(void) const {
    std::cout << "Not supported\n";
  };
};

struct FunctionDefinition : ExternalDeclaration {

};

struct Declaration : ExternalDeclaration {
  std::vector<DeclarationSpecifier *> * decl_specs;

  Declaration * add_spec(DeclarationSpecifier * spec) {
    decl_specs->push_back(spec);
    return this;
  }
};

struct PoundInclude : ExternalDeclaration {
  std::string include;
  bool local;
  PoundInclude(std::string include, bool local) : include(include),
    local(local) {}

  void print(void) const {
    std::cout << "#include " << (local ? "\"" : "<") << include <<
      (local ? "\"" : ">") << "\n";
  }
};

struct PoundDefine : ExternalDeclaration {
  std::string id;
  std::string body;
  PoundDefine(std::string id, std::string body) : id(id), body(body) {}

  void print(void) const {
    std::cout << "#define " << id << " " << body << "\n";
  }
};

struct PoundIfDef : ExternalDeclaration {
  std::string id;
  PoundIfDef(std::string id) : id(id) {}

  void print(void) const {
    std::cout << "#ifdef " << id << "\n";
  }
};

struct PoundIfNDef : ExternalDeclaration {
  std::string id;
  PoundIfNDef(std::string id) : id(id) {}

  void print(void) const {
    std::cout << "#ifndef " << id << "\n";
  }
};

struct PoundEndIf : ExternalDeclaration {
  void print(void) const {
    std::cout << "#endif\n";
  }
};

/*
struct ExternalDeclaration : Printable {
   * One of a variety of declaration types in a C Program
   * Roughly they are
   * - Preprocessor Directives
   * - Global declarations
   * - Function Definitions
  std::variant<Declaration *, PoundDefine *, PoundInclude *,
    PoundIfDef *, PoundIfNDef *, PoundEndIf *, FunctionDefinition *> decl;
  template<class T>
  ExternalDeclaration(T decl) : decl(decl) { }

  void print(void) const {
    if (std::holds_alternative<PoundDefine *>(decl)) {
      std::get<PoundDefine *>(decl)->print();
    } else if (std::holds_alternative<PoundInclude *>(decl)) {
      std::get<PoundInclude *>(decl)->print();
    } else if (std::holds_alternative<PoundIfDef *>(decl)) {
      std::get<PoundIfDef *>(decl)->print();
    } else if (std::holds_alternative<PoundIfNDef *>(decl)) {
      std::get<PoundIfNDef *>(decl)->print();
    } else if (std::holds_alternative<PoundEndIf *>(decl)) {
      std::get<PoundEndIf *>(decl)->print();
    } else {
      std::cout << "Other external declaration\n";
    }
  }
};
*/

struct TranslationUnit : Printable {
  /*
   * This is a list of declarations and non_code blocks, which make up the file
   */
  std::vector<ExternalDeclaration *> decls;
  std::vector<NonCode *> non_codes;

  TranslationUnit* add_declaration(ExternalDeclaration * decl) {
    decls.push_back(decl);
    return this;
  }

  TranslationUnit * add_non_code(NonCode * non_code) {
    non_codes.push_back(non_code);
    return this;
  }

  void print(void) const {
    for (const auto& decl : decls) {
      decl->print();
    }
  }
};

#endif  // NODES_HPP
