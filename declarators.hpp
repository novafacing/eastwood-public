#ifndef DECLARATORS_HPP
#define DECLARATORS_HPP

#include <string>
#include <vector>

#include "expressions.hpp"

struct StructSpecifier;
struct EnumerationSpecifier;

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
      case Spec::STRUCT:
      case Spec::ENUM:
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

  virtual ~DeclarationSpecifier() {}

  virtual void print(void);
};

struct TypeDefSpecifier : DeclarationSpecifier {
  std::string type;

  TypeDefSpecifier(std::string type) : DeclarationSpecifier(Spec::USER_DEFINED),
    type(type) {}

  virtual void print(void);
};

struct Pointer {
  std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers;

  Pointer(std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers) :
    qualifiers(qualifiers) {}

  virtual ~Pointer() {
    for (auto qual_list : *qualifiers) {
      for (auto decl_spec : *qual_list) {
        delete decl_spec;
      }
      delete qual_list;
    }
    delete qualifiers;
  }

  virtual void print(void);
};

struct PostfixDeclarator {
  virtual ~PostfixDeclarator() {}

  virtual void print(void) = 0;
};

struct ArrayDeclarator : PostfixDeclarator {
  bool is_static;
  std::vector<DeclarationSpecifier *> * type_qual_list;
  Expression * assignment;

  ArrayDeclarator(bool is_static,
                  std::vector<DeclarationSpecifier *> * type_qual_list,
                  Expression * assignment) : is_static(is_static),
    type_qual_list(type_qual_list), assignment(assignment) { }

  virtual ~ArrayDeclarator() {
    delete assignment;

    if (type_qual_list) {
      for (auto decl_spec : *type_qual_list) {
        delete decl_spec;
      }
      delete type_qual_list;
    }
  }

  virtual void print(void);
};

struct IdentifierDeclarator : PostfixDeclarator {
  std::string name;

  IdentifierDeclarator(std::string name) : name(name) {}

  virtual void print(void);
};

struct Declarator {
  std::vector<PostfixDeclarator *> * postfix_declarators;
  Pointer * pointer;
  std::string name;
  bool abstract;
  std::uint64_t line;

  Declarator(std::vector<PostfixDeclarator *> * postfix_declarators,
  Pointer * pointer, std::uint64_t line) :
    postfix_declarators(postfix_declarators), pointer(pointer), line(line) {

    if (postfix_declarators != NULL) {
      PostfixDeclarator * decl = postfix_declarators->front();
      auto id = dynamic_cast<IdentifierDeclarator *>(decl);
      if (id != NULL) {
        name = id->name;
        abstract = false;
      } else {
        abstract = true;
      }
    } else {
      abstract = true;
    }
  }

  virtual ~Declarator() {
    delete pointer;
    if (postfix_declarators) {
      for (auto pf_decl : *postfix_declarators) {
        delete pf_decl;
      }
    }
  }

  virtual void print(void);
};

struct FunctionPointerDeclarator : PostfixDeclarator {
  Declarator * declarator;

  FunctionPointerDeclarator(Declarator * declarator) : declarator(declarator) {}

  virtual ~FunctionPointerDeclarator() {
    delete declarator;
  }

  virtual void print(void);
};

struct TypeName {
  std::vector<DeclarationSpecifier *> * spec_qual_list;
  Declarator * abstract_decl;

  TypeName(std::vector<DeclarationSpecifier *> * spec_qual_list,
    Declarator * abstract_decl) : spec_qual_list(spec_qual_list),
    abstract_decl(abstract_decl) {}

  virtual ~TypeName() {
    delete abstract_decl;
    for (auto decl_spec : *spec_qual_list) {
      delete decl_spec;
    }
  }

  virtual void print(void);
};

struct ParameterDeclaration {
  std::vector<DeclarationSpecifier *> * declaration_specifiers;
  Declarator * declarator;

  ParameterDeclaration(
      std::vector<DeclarationSpecifier *> * declaration_specifiers,
      Declarator * declarator) :
    declaration_specifiers(declaration_specifiers), declarator(declarator) {}

  virtual ~ParameterDeclaration() {
    delete declarator;
    for (auto decl_spec : *declaration_specifiers) {
      delete decl_spec;
    }
  }

  virtual void print(void);
};

struct FunctionParamDeclarator : PostfixDeclarator {
  std::vector<ParameterDeclaration *> * param_list;
  std::vector<std::string> * id_list;

  FunctionParamDeclarator() :
    param_list(NULL), id_list(NULL) {}

  FunctionParamDeclarator(std::vector<ParameterDeclaration *> * param_list) :
    param_list(param_list), id_list(NULL) {}

  FunctionParamDeclarator(std::vector<std::string> * id_list) :
    param_list(NULL), id_list(id_list) {}

  virtual ~FunctionParamDeclarator() {
    if (param_list) {
      for (auto param_decl : *param_list) {
        delete param_decl;
      }
    }

    delete id_list;
  }

  virtual void print(void);
};

struct StructDeclarator {
  Declarator * declarator;
  Expression * const_expr;

  StructDeclarator(Declarator * declarator, Expression * const_expr) :
    declarator(declarator), const_expr(const_expr) {}

  virtual ~StructDeclarator() {
    delete declarator;
    delete const_expr;
  }

  virtual void print(void);
};

struct StructDeclaration {
  std::vector<DeclarationSpecifier *> * spec_qual_list;
  std::vector<StructDeclarator *> * struct_decl_list;

  StructDeclaration(std::vector<DeclarationSpecifier *> * spec_qual_list,
    std::vector<StructDeclarator *> * struct_decl_list) :
    spec_qual_list(spec_qual_list), struct_decl_list(struct_decl_list) {}

  virtual ~StructDeclaration() {
    for (auto decl_spec : *spec_qual_list) {
      delete decl_spec;
    }
    delete spec_qual_list;

    if (struct_decl_list) {
      for (auto struct_decl : *struct_decl_list) {
        delete struct_decl;
      }
      delete struct_decl_list;
    }
  }

  virtual void print(void);
};

struct StructSpecifier : DeclarationSpecifier {
  enum class Type {
    STRUCT,
    UNION,
  } type;
  std::string * name;
  std::vector<StructDeclaration *> * struct_decl_list;

  StructSpecifier(Type type, std::string * name,
      std::vector<StructDeclaration *> * struct_decl_list) :
      DeclarationSpecifier(Spec::STRUCT), type(type), name(name),
      struct_decl_list(struct_decl_list) {}

  virtual ~StructSpecifier() {
    delete name;
    if (struct_decl_list) {
      for (auto struct_decl : *struct_decl_list) {
        delete struct_decl;
      }
      delete struct_decl_list;
    }
  }

  virtual void print(void);
};

struct Enumerator {
  std::string enum_const;
  Expression * expr;

  Enumerator(std::string enum_const, Expression * expr) :
    enum_const(enum_const), expr(expr) {}

  virtual ~Enumerator() {
    delete expr;
  }

  virtual void print(void);
};

struct EnumerationSpecifier : DeclarationSpecifier {
  std::string * name;
  std::vector<Enumerator *> * enumerators;

  EnumerationSpecifier(std::string * name,
      std::vector<Enumerator *> * enumerators) :
      DeclarationSpecifier(Spec::ENUM), name(name), enumerators(enumerators) {}

  virtual ~EnumerationSpecifier() {
    delete name;
    if (enumerators) {
      for(auto enumerator : *enumerators) {
        delete enumerator;
      }
      delete enumerators;
    }
  }

  virtual void print(void);
};

struct Designator {
  virtual ~Designator() {}
  virtual void print(void) = 0;
};

struct ArrayDesignator : Designator {
  Expression * expr;

  ArrayDesignator(Expression * expr) : expr(expr) {}

  virtual ~ArrayDesignator() {
    delete expr;
  }

  virtual void print(void);
};

struct StructDesignator : Designator {
  std::string name;

  StructDesignator(std::string name) : name(name) {}

  virtual void print(void);
};

struct Initializer {
  virtual ~Initializer() {}
  virtual void print(void) = 0;
};

typedef std::vector<std::tuple<std::vector<Designator *> *, Initializer *>>
  InitializerList;

void print_initializer_list(InitializerList * initializer_list);

struct NestedInitializer : Initializer {
  InitializerList * initializer_list;

  NestedInitializer(InitializerList * initializer_list):
    initializer_list(initializer_list) {}

  virtual ~NestedInitializer() {
    for (auto [designators, initializer] : *initializer_list) {
      delete initializer;
      if (designators) {
        for (auto designator : *designators) {
          delete designator;
        }
      }
    }
  }

  virtual void print(void);
};

struct AssignmentInitializer : Initializer {
  Expression * expr;

  AssignmentInitializer(Expression * expr) : expr(expr) {}

  virtual ~AssignmentInitializer() {
    delete expr;
  }

  virtual void print(void);
};

struct InitDeclarator {
  Declarator * declarator;
  Initializer * initializer;
  bool assignment;

  InitDeclarator(Declarator * declarator, Initializer * initializer, bool assignment) :
    declarator(declarator), initializer(initializer), assignment(assignment) {}

  virtual ~InitDeclarator() {
    delete declarator;
    delete initializer;
  }

  bool has_assignment() { return assignment; }
  virtual void print(void);
};

#endif // DECLARATORS_HPP
