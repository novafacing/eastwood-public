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

#ifndef DECLARATORS_HPP_
#define DECLARATORS_HPP_

/* C++ System */
#include <string>
#include <tuple>
#include <vector>

/* Cyclic Dependency Forward Declarations */
struct Expression;
struct TypeName;
struct Designator;
struct Initializer;
typedef std::vector<std::tuple<std::vector<Designator *> *, Initializer *>>
  InitializerList;

/* Project */
#include "expressions.hpp"

struct StructSpecifier;
struct EnumerationSpecifier;

struct DeclarationSpecifier {
  /* Data Members */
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
    STRUCT,
    ENUM,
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
  } spec;

  /* Constructors & Destructors */
  explicit DeclarationSpecifier(Spec spec);
  virtual ~DeclarationSpecifier();

  /* Accessors & Mutators */
  SpecType get_spec_group(void);

  /* AST Passes */
  virtual void print(void);
};

struct TypeDefSpecifier : DeclarationSpecifier {
  /* Data Members */
  std::string type;

  /* Constructors & Destructors */
  explicit TypeDefSpecifier(std::string type);

  /* AST Passes */
  virtual void print(void);
};

struct Pointer {
  /* Data Members */
  std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers;

  /* Constructors & Destructors */
  explicit Pointer(
    std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers);
  virtual ~Pointer();

  /* AST Passes */
  virtual void print(void);
};

struct PostfixDeclarator {
  /* Data Members */

  /* Constructors & Destructors */
  virtual ~PostfixDeclarator();

  /* AST Passes */
  virtual void print(void) = 0;
};

struct ArrayDeclarator : PostfixDeclarator {
  /* Data Members */
  bool is_static;
  std::vector<DeclarationSpecifier *> * type_qual_list;
  Expression * assignment;

  /* Constructors & Destructors */
  ArrayDeclarator(bool is_static,
    std::vector<DeclarationSpecifier *> * type_qual_list,
    Expression * assignment);
  virtual ~ArrayDeclarator();

  /* AST Passes */
  virtual void print(void);
};

struct IdentifierDeclarator : PostfixDeclarator {
  /* Data Members */
  std::string name;

  /* Constructors & Destructors */
  explicit IdentifierDeclarator(std::string name);

  /* AST Passes */
  virtual void print(void);
};

struct Declarator {
  /* Data Members */
  std::vector<PostfixDeclarator *> * postfix_declarators;
  Pointer * pointer;
  std::string name;
  bool abstract;
  std::uint64_t line;

  /* Constructors & Destructors */
  Declarator(std::vector<PostfixDeclarator *> * postfix_declarators,
    Pointer * pointer, std::uint64_t line);
  virtual ~Declarator();

  /* AST Passes */
  virtual void print(void);
};

struct FunctionPointerDeclarator : PostfixDeclarator {
  /* Data Members */
  Declarator * declarator;

  /* Constructors & Destructors */
  explicit FunctionPointerDeclarator(Declarator * declarator);
  virtual ~FunctionPointerDeclarator();

  /* AST Passes */
  virtual void print(void);
};

struct ParameterDeclaration {
  /* Data Members */
  std::vector<DeclarationSpecifier *> * declaration_specifiers;
  Declarator * declarator;

  /* Constructors & Destructors */
  ParameterDeclaration(
    std::vector<DeclarationSpecifier *> * declaration_specifiers,
    Declarator * declarator);
  virtual ~ParameterDeclaration();

  /* AST Passes */
  virtual void print(void);
};

struct FunctionParamDeclarator : PostfixDeclarator {
  /* Data Members */
  std::vector<ParameterDeclaration *> * param_list;
  std::vector<std::string> * id_list;

  /* Constructors & Destructors */
  FunctionParamDeclarator();
  explicit FunctionParamDeclarator(
    std::vector<ParameterDeclaration *> * param_list);
  explicit FunctionParamDeclarator(std::vector<std::string> * id_list);
  virtual ~FunctionParamDeclarator();

  /* AST Passes */
  virtual void print(void);
};

struct StructDeclarator {
  /* Data Members */
  Declarator * declarator;
  Expression * const_expr;

  /* Constructors & Destructors */
  StructDeclarator(Declarator * declarator, Expression * const_expr);
  virtual ~StructDeclarator();

  /* AST Passes */
  virtual void print(void);
};

struct StructDeclaration {
  /* Data Members */
  std::vector<DeclarationSpecifier *> * spec_qual_list;
  std::vector<StructDeclarator *> * struct_decl_list;

  /* Constructors & Destructors */
  StructDeclaration(
    std::vector<DeclarationSpecifier *> * spec_qual_list,
    std::vector<StructDeclarator *> * struct_decl_list);
  virtual ~StructDeclaration();

  /* AST Passes */
  virtual void print(void);
};

struct StructSpecifier : DeclarationSpecifier {
  /* Data Members */
  enum class Type {
    STRUCT,
    UNION,
  } type;
  std::string * name;
  std::vector<StructDeclaration *> * struct_decl_list;

  /* Constructors & Destructors */
  StructSpecifier(Type type, std::string * name,
      std::vector<StructDeclaration *> * struct_decl_list);
  virtual ~StructSpecifier();

  /* AST Passes */
  virtual void print(void);
};

struct Enumerator {
  /* Data Members */
  std::string enum_const;
  Expression * expr;

  /* Constructors & Destructors */
  Enumerator(std::string enum_const, Expression * expr);
  virtual ~Enumerator();

  /* AST Passes */
  virtual void print(void);
};

struct EnumerationSpecifier : DeclarationSpecifier {
  /* Data Members */
  std::string * name;
  std::vector<Enumerator *> * enumerators;

  /* Constructors & Destructors */
  EnumerationSpecifier(std::string * name,
    std::vector<Enumerator *> * enumerators);
  virtual ~EnumerationSpecifier();

  /* AST Passes */
  virtual void print(void);
};

struct Designator {
  /* Data Members */

  /* Constructors & Destructors */
  virtual ~Designator();

  /* AST Passes */
  virtual void print(void) = 0;
};

struct ArrayDesignator : Designator {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit ArrayDesignator(Expression * expr);
  virtual ~ArrayDesignator();

  /* AST Passes */
  virtual void print(void);
};

struct StructDesignator : Designator {
  /* Data Members */
  std::string name;

  /* Constructors & Destructors */
  explicit StructDesignator(std::string name);

  /* AST Passes */
  virtual void print(void);
};

struct Initializer {
  /* Data Members */

  /* Constructors & Destructors */
  virtual ~Initializer();

  /* AST Passes */
  virtual void print(void) = 0;
};

typedef std::vector<std::tuple<std::vector<Designator *> *, Initializer *>>
  InitializerList;

void print_initializer_list(InitializerList * initializer_list);

struct NestedInitializer : Initializer {
  /* Data Members */
  InitializerList * initializer_list;

  /* Constructors & Destructors */
  explicit NestedInitializer(InitializerList * initializer_list);
  virtual ~NestedInitializer();

  /* AST Passes */
  virtual void print(void);
};

struct AssignmentInitializer : Initializer {
  /* Data Members */
  Expression * expr;

  /* Constructors & Destructors */
  explicit AssignmentInitializer(Expression * expr);
  virtual ~AssignmentInitializer();

  /* AST Passes */
  virtual void print(void);
};

struct NonISOEmptyInitializer : Initializer {
  /* Data Members */

  /* Constructors & Destructors */

  /* AST Passes */
  virtual void print(void);
};


struct InitDeclarator {
  /* Data Members */
  Declarator * declarator;
  Initializer * initializer;
  bool assignment;

  /* Constructors & Destructors */
  InitDeclarator(Declarator * declarator, Initializer * initializer,
    bool assignment);
  virtual ~InitDeclarator();

  /* Accessors & Mutators */
  bool has_assignment();

  /* AST Passes */
  virtual void print(void);
};

struct TypeName {
  /* Data Members */
  std::vector<DeclarationSpecifier *> * spec_qual_list;
  Declarator * abstract_decl;

  /* Constructors & Destructors */
  TypeName(std::vector<DeclarationSpecifier *> * spec_qual_list,
    Declarator * abstract_decl);
  virtual ~TypeName();

  /* AST Passes */
  virtual void print(void);
};

#endif  // DECLARATORS_HPP_
