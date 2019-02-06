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

#include "nodes.hpp"

/*
 ************************************************
 * EXPRESSIONS
 ************************************************
 */

void PrimaryExpression::print(void) {
  std::cout << expr;
}

void ParenExpression::print(void) {
  std::cout << "(";
  expr->print();
  std::cout << ")";
}

void StructInitExpr::print(void) {
  std::cout << "(" << name << ") ";
  print_initializer_list(initializer_list);
}

void FunctionCall::print(void) {
  std::cout << "(";
  if (!args->empty()) {
    auto it = args->begin();
    for (; it != args->end()-1; it++) {
      (*it)->print();
      std::cout << ", ";
    }
    (*it)->print();
  }
  std::cout << ")";
}

void ArrayAccess::print(void) {
  std::cout << "[";
  expr->print();
  std::cout << "]";
}

void StructAccess::print(void) {
  if (pointer) {
    std::cout << "->";
  } else {
    std::cout << ".";
  }
  std::cout << field;
}

void IncPostfixExpr::print(void) {
  std::cout << "++";
}

void DecPostfixExpr::print(void) {
  std::cout << "--";
}

void PostfixExpressions::print(void) {
  for (auto pe : *postfix_expressions) {
    pe->print();
  }
}

void IncUnaryExpr::print(void) {
  std::cout << "++";
  expr->print();
}

void DecUnaryExpr::print(void) {
  std::cout << "--";
  expr->print();
}

void UnaryOpExpr::print(void) {
  switch (op) {
    case Op::REFERENCE:
      std::cout << "&";
      break;
    case Op::DEREFERENCE:
      std::cout << "*";
      break;
    case Op::POSITIVE:
      std::cout << "+";
      break;
    case Op::NEGATIVE:
      std::cout << "-";
      break;
    case Op::BIT_NEGATION:
      std::cout << "~";
      break;
    case Op::LOG_NEGATION:
      std::cout << "!";
      break;
  }
  expr->print();
}

void TypeExpression::print(void) {
  std::cout << "DEPRECATED";
}

void SizeofExpr::print(void) {
  std::cout << "sizeof (";
  expr->print();
  std::cout << ")";
}

void CastExpression::print(void) {
  std::cout << "(";
  type_name->print();
  std::cout << ") ";
  expr->print();
}

void MultExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::MULT:
      std::cout << "*";
      break;
    case Op::DIV:
      std::cout << "/";
      break;
    case Op::MOD:
      std::cout << "%";
      break;
  }
  std::cout << " ";
  right->print();
}

void AddExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::ADD:
      std::cout << "+";
      break;
    case Op::SUB:
      std::cout << "-";
      break;
  }
  std::cout << " ";
  right->print();
}

void ShiftExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::RIGHT:
      std::cout << ">>";
      break;
    case Op::LEFT:
      std::cout << "<<";
      break;
  }
  std::cout << " ";
  right->print();
}

void RelationalExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::LT:
      std::cout << "<";
      break;
    case Op::LE:
      std::cout << "<=";
      break;
    case Op::GE:
      std::cout << ">=";
      break;
    case Op::GT:
      std::cout << ">";
      break;
  }
  std::cout << " ";
  right->print();
}

void EqualityExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::EQ:
      std::cout << "==";
      break;
    case Op::NEQ:
      std::cout << "!=";
      break;
  }
  std::cout << " ";
  right->print();
}

void AndExpression::print(void) {
  left->print();
  std::cout << " & ";
  right->print();
}

void XorExpression::print(void) {
  left->print();
  std::cout << " ^ ";
  right->print();
}

void OrExpression::print(void) {
  left->print();
  std::cout << " | ";
  right->print();
}

void LogAndExpression::print(void) {
  left->print();
  std::cout << " && ";
  right->print();
}

void LogOrExpression::print(void) {
  left->print();
  std::cout << " || ";
  right->print();
}

void ConditionalExpression::print(void) {
  condition->print();
  std::cout << " ? ";
  left->print();
  std::cout << " : ";
  right->print();
}

void ComaExpression::print(void) {
  expressions[0]->print();
  for (std::size_t i = 1; i < expressions.size(); i++) {
    std::cout << ", ";
    expressions[i]->print();
  }
}

void AssignmentExpression::print(void) {
  left->print();
  std::cout << " ";
  switch (op) {
    case Op::ASSIGN:
      std::cout << "=";
      break;
    case Op::MUL_ASSIGN:
      std::cout << "*=";
      break;
    case Op::DIV_ASSIGN:
      std::cout << "/=";
      break;
    case Op::MOD_ASSIGN:
      std::cout << "%=";
      break;
    case Op::ADD_ASSIGN:
      std::cout << "+=";
      break;
    case Op::SUB_ASSIGN:
      std::cout << "-=";
      break;
    case Op::LEFT_ASSIGN:
      std::cout << "<=";
      break;
    case Op::RIGHT_ASSIGN:
      std::cout << ">=";
      break;
    case Op::AND_ASSIGN:
      std::cout << "&=";
      break;
    case Op::OR_ASSIGN:
      std::cout << "|=";
      break;
    case Op::XOR_ASSIGN:
      std::cout << "^=";
      break;
  }
  std::cout << " ";
  right->print();
}


/*
 ************************************************
 * DECLARATORS
 ************************************************
 */

void print_initializer_list(InitializerList * initializer_list) {
  std::cout << "{ ";
  for (auto& [designators, initializer] : *initializer_list) {
    for (auto designator : *designators) {
      designator->print();
    }
    initializer->print();
    std::cout << ", ";
  }
  std::cout << "}";
}

void DeclarationSpecifier::print(void) {
  switch (spec) {
    case Spec::TYPEDEF:
      std::cout << "typedef";
      break;
    case Spec::EXTERN:
      std::cout << "extern";
      break;
    case Spec::STATIC:
      std::cout << "static";
      break;
    case Spec::THREAD_LOCAL:
      std::cout << "Thread_local";
      break;
    case Spec::AUTO:
      std::cout << "auto";
      break;
    case Spec::REGISTER:
      std::cout << "register";
      break;

    case Spec::VOID:
      std::cout << "void";
      break;
    case Spec::CHAR:
      std::cout << "char";
      break;
    case Spec::SHORT:
      std::cout << "short";
      break;
    case Spec::INT:
      std::cout << "int";
      break;
    case Spec::LONG:
      std::cout << "long";
      break;
    case Spec::FLOAT:
      std::cout << "float";
      break;
    case Spec::DOUBLE:
      std::cout << "double";
      break;
    case Spec::SIGNED:
      std::cout << "signed";
      break;
    case Spec::UNSIGNED:
      std::cout << "unsigned";
      break;
    case Spec::BOOL:
      std::cout << "_Bool";
      break;
    case Spec::COMPLEX:
      std::cout << "_Complex";
      break;
    case Spec::IMAGINARY:
      std::cout << "_Imaginary";
      break;
    case Spec::USER_DEFINED:
      // TODO(brian) handle user defined types
      dynamic_cast<TypeDefSpecifier*>(this)->print();
      break;
    case Spec::STRUCT:
      // TODO(brian) handle structs
      dynamic_cast<StructSpecifier*>(this)->print();
      break;
    case Spec::ENUM:
      // TODO(brian) handle enums
      dynamic_cast<EnumerationSpecifier*>(this)->print();
      break;

    case Spec::CONST:
      std::cout << "const";
      break;
    case Spec::RESTRICT:
      std::cout << "restrict";
      break;
    case Spec::VOLATILE:
      std::cout << "volatile";
      break;
    case Spec::ATOMIC:
      std::cout << "_Atomic";
      break;

    case Spec::INLINE:
      std::cout << "inline";
      break;
    case Spec::NORETURN:
      std::cout << "_Noreturn";
      break;

    case Spec::ALIGNAS:
      std::cout << "_Alignas";
      break;
  }
}

void TypeDefSpecifier::print(void) {
  std::cout << type;
}

void Pointer::print(void) {
  for (auto quals : *qualifiers) {
    std::cout << "* ";
    for (auto spec : *quals) {
      spec->print();
      std::cout << " ";
    }
  }
}

void ArrayDeclarator::print(void) {
  std::cout << "[";
  if (is_static) {
    std::cout << "static ";
  }
  if (type_qual_list) {
    for (auto spec : *type_qual_list) {
      spec->print();
      std::cout << " ";
    }
  }
  if (assignment) {
    assignment->print();
  }
  std::cout << "]";
}

void IdentifierDeclarator::print(void) {
  std::cout << name;
}

void Declarator::print(void) {
  if (pointer) {
    pointer->print();
    std::cout << " ";
  }
  for (auto decl : *postfix_declarators) {
    decl->print();
  }
}

void FunctionPointerDeclarator::print(void) {
  declarator->print();
}

void TypeName::print(void) {
  for (auto spec_qual : *spec_qual_list) {
    spec_qual->print();
    std::cout << " ";
  }
  if (abstract_decl) {
    abstract_decl->print();
  }
}

void ParameterDeclaration::print(void) {
  for (auto decl_spec : *declaration_specifiers) {
    decl_spec->print();
    std::cout << " ";
  }

  if (declarator) {
    declarator->print();
  }
}

void FunctionParamDeclarator::print(void) {
  std::cout << "(";
  if (param_list) {
    param_list->front()->print();
    for (auto it = param_list->begin()+1; it != param_list->end(); it++) {
      std::cout << ", ";
      (*it)->print();
    }
  } else if (id_list) {
    std::cout << id_list->front();
    for (auto it = id_list->begin()+1; it != id_list->end(); it++) {
      std::cout << ", " << *it;
    }
  }
  std::cout << ")";
}

void StructDeclarator::print(void) {
  declarator->print();
  std::cout << " : ";
  const_expr->print();
}

void StructDeclaration::print(void) {
  for (auto spec_qual : *spec_qual_list) {
    spec_qual->print();
    std::cout << " ";
  }
  if (struct_decl_list) {
    for (auto decl : *struct_decl_list) {
      decl->print();
      std::cout << " ";
    }
  }
  std::cout << ";";
}

void StructSpecifier::print(void) {
  switch (type) {
    case Type::STRUCT:
      std::cout << "struct";
      break;
    case Type::UNION:
      std::cout << "union";
      break;
  }
  if (name) {
    std::cout << " " << *name;
  }
  if (struct_decl_list) {
    std::cout << " {\n";
    for (auto struct_decl : *struct_decl_list) {
      struct_decl->print();
      std::cout << "\n";
    }
    std::cout << "}";
  }
}

void Enumerator::print(void) {
  std::cout << enum_const;
  if (expr) {
    std::cout << " = ";
    expr->print();
  }
}

void EnumerationSpecifier::print(void) {
  std::cout << "enum ";
  if (name) {
    std::cout << *name << " ";
  }
  if (enumerators) {
  std::cout << "{\n";
  for (auto enumerator : *enumerators) {
    enumerator->print();
  }
  std::cout << "}";
  }
}

void ArrayDesignator::print(void) {
  std::cout << "[";
  expr->print();
  std::cout << "]";
}

void StructDesignator::print(void) {
  std::cout << "." << name;
}

void NestedInitializer::print(void) {
  print_initializer_list(initializer_list);
}

void AssignmentInitializer::print(void) {
  expr->print();
}

void NonISOEmptyInitializer::print(void) {
  // this function is a nop
}

void InitDeclarator::print(void) {
  declarator->print();
  if (initializer) {
    std::cout << " = ";
    initializer->print();
  }
}

/*
 ************************************************
 * STATEMENTS
 ************************************************
 */

void ExpressionStatement::print(void) {
  if (expr) {
    expr->print();
  }
  std::cout << ";";
}

void GotoLabelStatement::print(void) {
  std::cout << id << " : ";
  nested_stmt->print();
}

void CaseLabelStatement::print(void) {
  std::cout << "case ";
  expr->print();
  std::cout << " : ";
  nested_stmt->print();
}

void DefaultLabelStatement::print(void) {
  std::cout << "default : ";
  nested_stmt->print();
}

void GotoStatement::print(void) {
  std::cout << "goto " << id << ";";
}

void JumpStatement::print(void) {
  switch (type) {
    case Type::BREAK:
      std::cout << "break";
      break;
    case Type::CONTINUE:
      std::cout << "continue";
      break;
  }
  std::cout << ";";
}

void ReturnStatement::print(void) {
  std::cout << "return";
  if (expr) {
    std::cout << " ";
    expr->print();
  }
  std::cout << ";";
}

void IfStatement::print(void) {
  std::cout << "if (";
  condition->print();
  std::cout << ") ";
  left->print();
  if (right) {
    std::cout << " else ";
    right->print();
  }
}

void CaseStatement::print(void) {
  std::cout << "switch (";
  condition->print();
  std::cout << ") ";
  body->print();
}

void WhileStatement::print(void) {
  switch (type) {
    case Type::WHILE:
      std::cout << "while (";
      condition->print();
      std::cout << ") ";
      body->print();
    case Type::DO_WHILE:
      std::cout << "do ";
      body->print();
      std::cout << " while (";
      condition->print();
      std::cout << ");";
  }
}

void ForStatement::print(void) {
  std::cout << "for (";
  if (initialization) {
    initialization->print();
  } else {
    std::cout << ";";
  }
  if (condition) {
    initialization->print();
  } else {
    std::cout << ";";
  }
  if (increment) {
    initialization->print();
  } else {
    std::cout << ";";
  }
  std::cout << ") ";
}

void CompoundStatement::print(void) {
  std::cout << "{\n";
  for (auto stmt : *statements) {
    stmt->print();
    std::cout << "\n";
  }
  std::cout << "}\n";
}

/*
************************************************
* EXTERNAL DECLARATIONS
************************************************
*/

void Declaration::print(void) {
  for (auto decl_spec : *decl_specs) {
    decl_spec->print();
    std::cout << " ";
  }
  if (init_decl_list) {
    init_decl_list->front()->print();
    for (auto it = init_decl_list->begin()+1;
        it != init_decl_list->end(); it++) {
      std::cout << ", ";
      (*it)->print();
    }
  }
  std::cout << ";";
}


void FunctionDefinition::print(void) {
  for (auto decl_spec : *decl_specs) {
    decl_spec->print();
    std::cout << " ";
  }
  decl->print();
  if (decls) {
    std::cout << "\n";
    for (auto declaration : *decls) {
      declaration->print();
      std::cout << "\n";
    }
  } else {
    std::cout << " ";
  }
  statement->print();
  std::cout << "\n";
}

void PoundInclude::print(void) {
  std::cout << "#include " << (local ? "\"" : "<") << include <<
    (local ? "\"" : ">") << "\n";
}

void PoundDefine::print(void) {
  std::cout << "#define " << id << " " << body << "\n";
}

void PoundIfDef::print(void) {
  std::cout << "#ifdef " << id << "\n";
}

void PoundIfNDef::print(void) {
  std::cout << "#ifndef " << id << "\n";
}

void PoundEndIf::print(void) {
  std::cout << "#endif\n";
}

/*
************************************************
* TRANSLATION UNIT
************************************************
*/

void TranslationUnit::print(void) {
  for (const auto& decl : decls) {
    decl->print();
  }
}
