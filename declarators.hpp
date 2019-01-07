#ifndef DECLARATORS_HPP
#define DECLARATORS_HPP

#include <string>
#include <vector>

#include "expressions.hpp"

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

#endif // DECLARATORS_HPP
