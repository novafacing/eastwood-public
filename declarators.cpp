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

#include "declarators.hpp"

#include <string>
#include <vector>

/**************************************
 * DeclarationSpecifier
 **************************************
 */
DeclarationSpecifier::DeclarationSpecifier(Spec spec) :
  spec(spec) {}

DeclarationSpecifier::~DeclarationSpecifier() {}

DeclarationSpecifier::SpecType DeclarationSpecifier::get_spec_group(void) {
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

/**************************************
 * TypeDefSpecifier
 **************************************
 */
TypeDefSpecifier::TypeDefSpecifier(std::string type) :
  DeclarationSpecifier(Spec::USER_DEFINED),
  type(type) {}

/**************************************
 * Pointer
 **************************************
 */
Pointer::Pointer(
  std::vector<std::vector<DeclarationSpecifier *> *> * qualifiers) :
  qualifiers(qualifiers) {}

Pointer::~Pointer() {
  for (auto qual_list : *qualifiers) {
    for (auto decl_spec : *qual_list) {
      delete decl_spec;
    }
    delete qual_list;
  }
  delete qualifiers;
}

/**************************************
 * PostfixDeclarator
 **************************************
 */
PostfixDeclarator::~PostfixDeclarator() {}

/**************************************
 * ArrayDeclarator
 **************************************
 */
ArrayDeclarator::ArrayDeclarator(bool is_static,
    std::vector<DeclarationSpecifier *> * type_qual_list,
    Expression * assignment) :
  is_static(is_static), type_qual_list(type_qual_list), assignment(assignment)
{}

ArrayDeclarator::~ArrayDeclarator() {
  delete assignment;

  if (type_qual_list) {
    for (auto decl_spec : *type_qual_list) {
      delete decl_spec;
    }
    delete type_qual_list;
  }
}

/**************************************
 * IdentifierDeclarator
 **************************************
 */
IdentifierDeclarator::IdentifierDeclarator(std::string name) :
  name(name) {}

/**************************************
 * Declarator
 **************************************
 */
Declarator::Declarator(std::vector<PostfixDeclarator *> * postfix_declarators,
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

Declarator::~Declarator() {
  delete pointer;
  if (postfix_declarators) {
    for (auto pf_decl : *postfix_declarators) {
      delete pf_decl;
    }
  }
}

/**************************************
 * FunctionPointerDeclarator
 **************************************
 */
FunctionPointerDeclarator::FunctionPointerDeclarator(Declarator * declarator) :
  declarator(declarator) {}

FunctionPointerDeclarator::~FunctionPointerDeclarator() {
  delete declarator;
}

/**************************************
 * ParameterDeclaration
 **************************************
 */
ParameterDeclaration::ParameterDeclaration(
  std::vector<DeclarationSpecifier *> * declaration_specifiers,
  Declarator * declarator) :
  declaration_specifiers(declaration_specifiers), declarator(declarator) {}

ParameterDeclaration::~ParameterDeclaration() {
  delete declarator;
  for (auto decl_spec : *declaration_specifiers) {
    delete decl_spec;
  }
}

/**************************************
 * FunctionParamDeclaration
 **************************************
 */
FunctionParamDeclarator::FunctionParamDeclarator() :
  param_list(NULL), id_list(NULL) {}

FunctionParamDeclarator::FunctionParamDeclarator(
  std::vector<ParameterDeclaration *> * param_list) :
  param_list(param_list), id_list(NULL) {}

FunctionParamDeclarator::FunctionParamDeclarator(
  std::vector<std::string> * id_list) :
  param_list(NULL), id_list(id_list) {}

FunctionParamDeclarator::~FunctionParamDeclarator() {
  if (param_list) {
    for (auto param_decl : *param_list) {
      delete param_decl;
    }
  }

  delete id_list;
}

/**************************************
 * StructDeclarator
 **************************************
 */
StructDeclarator::StructDeclarator(Declarator * declarator,
  Expression * const_expr) :
  declarator(declarator), const_expr(const_expr) {}

StructDeclarator::~StructDeclarator() {
  delete declarator;
  delete const_expr;
}

/**************************************
 * StructDeclaration
 **************************************
 */
StructDeclaration::StructDeclaration(
  std::vector<DeclarationSpecifier *> * spec_qual_list,
  std::vector<StructDeclarator *> * struct_decl_list) :
  spec_qual_list(spec_qual_list), struct_decl_list(struct_decl_list) {}

StructDeclaration::~StructDeclaration() {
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

/**************************************
 * StructSpecifier
 **************************************
 */
StructSpecifier::StructSpecifier(Type type, std::string * name,
    std::vector<StructDeclaration *> * struct_decl_list) :
    DeclarationSpecifier(Spec::STRUCT), type(type), name(name),
    struct_decl_list(struct_decl_list) {}

StructSpecifier::~StructSpecifier() {
  delete name;
  if (struct_decl_list) {
    for (auto struct_decl : *struct_decl_list) {
      delete struct_decl;
    }
    delete struct_decl_list;
  }
}

/**************************************
 * Enumerator
 **************************************
 */
Enumerator::Enumerator(std::string enum_const, Expression * expr) :
  enum_const(enum_const), expr(expr) {}

Enumerator::~Enumerator() {
  delete expr;
}

/**************************************
 * EnumerationSpecifier
 **************************************
 */
EnumerationSpecifier::EnumerationSpecifier(std::string * name,
  std::vector<Enumerator *> * enumerators) :
  DeclarationSpecifier(Spec::ENUM), name(name), enumerators(enumerators) {}

EnumerationSpecifier::~EnumerationSpecifier() {
  delete name;
  if (enumerators) {
    for (auto enumerator : *enumerators) {
      delete enumerator;
    }
    delete enumerators;
  }
}

/**************************************
 * Designator
 **************************************
 */
Designator::~Designator() {}

/**************************************
 * ArrayDesignator
 **************************************
 */
ArrayDesignator::ArrayDesignator(Expression * expr) : expr(expr) {}

ArrayDesignator::~ArrayDesignator() {
  delete expr;
}

/**************************************
 * StructDesignator
 **************************************
 */
StructDesignator::StructDesignator(std::string name) :
  name(name) {}

/**************************************
 * Initializer
 **************************************
 */
Initializer::~Initializer() {}

/**************************************
 * NestedInitializer
 **************************************
 */
NestedInitializer::NestedInitializer(InitializerList * initializer_list) :
  initializer_list(initializer_list) {}

NestedInitializer::~NestedInitializer() {
  for (auto[designators, initializer] : *initializer_list) {
    delete initializer;
    if (designators) {
      for (auto designator : *designators) {
        delete designator;
      }
    }
  }
}

/**************************************
 * AssignmentInitializer
 **************************************
 */
AssignmentInitializer::AssignmentInitializer(Expression * expr) :
  expr(expr) {}

AssignmentInitializer::~AssignmentInitializer() {
  delete expr;
}

/**************************************
 * InitDeclarator
 **************************************
 */
InitDeclarator::InitDeclarator(Declarator * declarator,
  Initializer * initializer, bool assignment) :
  declarator(declarator), initializer(initializer), assignment(assignment) {}

InitDeclarator::~InitDeclarator() {
  delete declarator;
  delete initializer;
}

bool InitDeclarator::has_assignment() {
  return assignment;
}

/**************************************
 * NonISOEmptyInitializer
 **************************************
 */

/**************************************
 * TypeName
 **************************************
 */
TypeName::TypeName(std::vector<DeclarationSpecifier *> * spec_qual_list,
  Declarator * abstract_decl) :
  spec_qual_list(spec_qual_list), abstract_decl(abstract_decl) {}

TypeName::~TypeName() {
  delete abstract_decl;
  for (auto decl_spec : *spec_qual_list) {
    delete decl_spec;
  }
}
