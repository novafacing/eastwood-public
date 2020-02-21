 %code requires
{
  #define YYPARSE_PARAM scanner
  #define YYLEX_PARAM scanner

  //extern "C" int yylex();
  //int yylex ( YYSTYPE * lvalp, yyscan_t scanner );
  //extern "C" void yyerror();
  int yylex (union YYSTYPE * yyval_param, struct YYLTYPE * yylloc_param);
  extern int yyerror(struct YYLTYPE * yylloc_param, const char *s);
  #include <map>
  extern std::map<std::string, int> symtab;

  #include "linter.hpp"
  #include "error.hpp"
  #include "nodes.hpp"
  #include "check_function_returns.hpp"

  #include "y.tab.hh"

  extern bool in_function;
  extern int better_lineno;
}

%glr-parser
%locations
%define api.pure

%union
{
  char * chars;
  std::string * string;
  Declarator * declarator;
  NonCode * non_code;
  TranslationUnit * translation_unit;
  ExternalDeclaration * external_declaration;
  Declaration * declaration;
  std::vector<Declaration *> * declarations;
  FunctionDefinition * function_definition;
  DeclarationSpecifier * declaration_specifier;
  std::vector<DeclarationSpecifier *> * declaration_specifiers;
  Pointer * pointer;
  PrimaryExpression * primary_expression;
  PostfixExpression * postfix_expression;
  PostfixExpressions * postfix_expressions;
  UnaryOpExpr::Op unary_op;
  MultExpression::Op mult_op;
  AddExpression::Op add_op;
  ShiftExpression::Op shift_op;
  RelationalExpression::Op rel_op;
  AssignmentExpression::Op assign_op;
  EqualityExpression::Op eq_op;
  UnaryExpression * unary_expression;
  CastExpression * cast_expression;
  Expression * expression;
  ComaExpression * coma_expression;
  std::vector<Expression *> * expressions;
  Statement_ * statement;
  std::vector<Statement_ *> * statements;
  PostfixDeclarator * postfix_declarator;
  std::vector<PostfixDeclarator *> * postfix_declarators;
  TypeName * type_name;
  ParameterDeclaration * parameter_declaration;
  std::vector<ParameterDeclaration *> * parameter_declarations;
  StructSpecifier::Type struct_or_union;
  StructDeclarator * struct_declarator;
  std::vector<StructDeclarator *> * struct_declarators;
  StructDeclaration * struct_declaration;
  std::vector<StructDeclaration *> * struct_declarations;
  StructSpecifier * struct_specifier;
  PoundDefine * define;
  PoundDefine * undefine;
  EnumerationSpecifier * enum_specifier;
  Enumerator * enumerator;
  std::vector<Enumerator *> * enumerators;
  std::vector<std::string> * strings;
  Initializer * initializer;
  Designator * designator;
  std::vector<Designator *> * designators;
  std::vector<std::tuple<std::vector<Designator *> *, Initializer *>> * initializer_list;
  InitDeclarator * init_declarator;
  std::vector<InitDeclarator *> * init_declarators;
  std::tuple<std::vector<Statement_ *> *, std::vector<NonCode *> *> * block_item_list;
}

%token  <chars> IDENTIFIER GLOBAL_INCLUDE STRING_LITERAL DEFINE_ID DEFINE_BODY SL_COMMENT ML_COMMENT
%token <chars> I_CONSTANT F_CONSTANT ENUMERATION_CONSTANT FUNC_NAME TYPEDEF_NAME
%token <non_code> NON_CODE
%token  INCLUDE DEFINE ENDIF IFDEF IFNDEF UNDEF
%token  SIZEOF
%token	PTR_OP INC_OP DEC_OP LEFT_OP RIGHT_OP LE_OP GE_OP EQ_OP NE_OP
%token	AND_OP OR_OP MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN ADD_ASSIGN
%token	SUB_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN AND_ASSIGN
%token	XOR_ASSIGN OR_ASSIGN

%token	TYPEDEF EXTERN STATIC AUTO REGISTER INLINE
%token	CONST RESTRICT VOLATILE
%token	BOOL CHAR SHORT INT LONG SIGNED UNSIGNED FLOAT DOUBLE VOID
%token	COMPLEX IMAGINARY 
%token	STRUCT UNION ENUM ELLIPSIS

%token	CASE DEFAULT IF ELSE SWITCH WHILE DO FOR GOTO CONTINUE BREAK RETURN

%token	ALIGNAS ALIGNOF ATOMIC GENERIC NORETURN STATIC_ASSERT THREAD_LOCAL

%token	SPACE TAB NEWLINE

%type <declaration> declaration
%type <declarations> declaration_list
%type <function_definition> function_definition
%type <non_code> non_code non_code_list
%type <translation_unit> translation_unit translation_unit_no_trailing_noncode

%type <external_declaration> external_declaration
%type <define> define
%type <undefine> undefine
%type <declaration_specifier> storage_class_specifier function_specifier alignment_specifier type_qualifier type_specifier
%type <declaration_specifiers> declaration_specifiers type_qualifier_list specifier_qualifier_list
%type <postfix_declarator> function_param_declarator array_declarator
%type <postfix_declarators> direct_abstract_declarator direct_declarator
%type <declarator> declarator abstract_declarator
%type <type_name> type_name
%type <struct_or_union> struct_or_union
%type <struct_declarator> struct_declarator
%type <struct_declarators> struct_declarator_list
%type <struct_declaration> struct_declaration
%type <struct_declarations> struct_declaration_list
%type <struct_specifier> struct_or_union_specifier
%type <enum_specifier> enum_specifier
%type <enumerator> enumerator
%type <enumerators> enumerator_list
%type <designator> designator
%type <designators> designator_list designation
%type <initializer> initializer;
%type <initializer_list> initializer_list
%type <init_declarator> init_declarator
%type <init_declarators> init_declarator_list

%type <parameter_declaration> parameter_declaration
%type <parameter_declarations> parameter_list parameter_type_list

%type <pointer> pointer

%type <chars> constant enumeration_constant
%type <string> string string_literal
%type <strings> identifier_list

%type <unary_op> unary_operator
%type <mult_op> multiplicative_operator
%type <add_op> additive_operator
%type <shift_op> shift_operator
%type <rel_op> relational_operator
%type <eq_op> equality_operation
%type <assign_op> assignment_operator

%type <expression> primary_expression unary_expression
%type <expression> cast_expression multiplicative_expression additive_expression
%type <expression> shift_expression relational_expression and_expression
%type <expression> exclusive_or_expression inclusive_or_expression
%type <expression> logical_and_expression logical_or_expression
%type <expression> assignment_expression conditional_expression
%type <expression> equality_expression constant_expression
%type <expressions> argument_expression_list
%type <coma_expression> expression
%type <postfix_expressions> postfix_expression

%type <statement> expression_statement labeled_statement compound_statement
%type <statement> selection_statement iteration_statement jump_statement
%type <statement> statement block_item
%type <block_item_list> block_item_list

%start translation_unit
%%

primary_expression
  : IDENTIFIER {
      $$ = new PrimaryExpression(PrimaryExpression::Type::ID, $1,
        @1.first_line);
    }
  | constant {
      $$ = new PrimaryExpression(PrimaryExpression::Type::CONSTANT, $1,
        @1.first_line);
    }
  | string {
      $$ = new PrimaryExpression(PrimaryExpression::Type::STRING, *$1,
        @1.first_line);
      delete $1;
    }
  | '(' non_code expression non_code ')' {
      $$ = new ParenExpression($3);
    }
  | generic_selection {
      $$ = new PrimaryExpression(PrimaryExpression::Type::GENERIC, "TODO",
        @1.first_line);
    }
  ;

constant
  : I_CONSTANT {		/* includes character_constant */
      $$ = $1;
    }
  | F_CONSTANT {
      $$ = $1;
    }
  | ENUMERATION_CONSTANT {	/* after it has been defined as such */
      $$ = $1;
    }
  ;

enumeration_constant		/* before it has been defined as such */
  : IDENTIFIER {
      $$ = $1;
    }
  ;

string_literal
  : STRING_LITERAL {
      $$ = new std::string($1);
      free($1);
    }
  | string_literal non_code STRING_LITERAL {
      $$ = $1;
      $$->append($3);
      free($3);
    }

string
  : string_literal {
      $$ = $1;
    }
  | FUNC_NAME {
      $$ = new std::string($1);
      free($1);
    }
  ;

generic_selection
  : GENERIC non_code '(' non_code assignment_expression non_code ',' non_code generic_assoc_list non_code ')' {
      check_internal_spacing($6, @6.first_line-1);
    }
  ;

generic_assoc_list
  : generic_association
  | generic_assoc_list non_code ',' non_code generic_association {
      check_internal_spacing($4, @4.first_line-1);
    }
  ;

generic_association
  : type_name non_code ':' non_code assignment_expression
  | DEFAULT non_code ':' non_code assignment_expression
  ;

postfix_expression
  : primary_expression {
      $$ = new PostfixExpressions();
      $$->push_back($1);
    }
  | postfix_expression non_code '[' non_code expression non_code ']' {
      $$ = $1;

      check_unary_data_ref_spacing($2, @1.first_line-1);

      $$->push_back(new ArrayAccess($5));
    }
  | postfix_expression non_code '(' non_code ')' {
      $$ = $1;

      check_function_spacing($2, @1.first_line-1);

      $$->push_back(new FunctionCall(new std::vector<Expression *>()));
    }
  | postfix_expression non_code '(' non_code argument_expression_list non_code ')' {
      $$ = $1;

      check_function_spacing($2, @1.first_line-1);

      $$->push_back(new FunctionCall($5));
    }
  | postfix_expression non_code '.' non_code IDENTIFIER {
      $$ = $1;

      check_unary_data_ref_spacing($2, @1.first_line-1);
      check_unary_data_ref_spacing($4, @1.first_line-1);

      $$->push_back(new StructAccess($5, false));
    }
  | postfix_expression non_code PTR_OP non_code IDENTIFIER {
      $$ = $1;

      check_unary_data_ref_spacing($2, @1.first_line-1);
      check_unary_data_ref_spacing($4, @1.first_line-1);

      $$->push_back(new StructAccess($5, true));
    }
  | postfix_expression non_code INC_OP {
      $$ = $1;

      check_unary_data_ref_spacing($2, @1.first_line-1);

      $$->push_back(new IncPostfixExpr());
    }
  | postfix_expression non_code DEC_OP {
      $$ = $1;

      check_unary_data_ref_spacing($2, @1.first_line-1);

      $$->push_back(new DecPostfixExpr());
    }
  | '(' non_code type_name non_code ')' non_code '{' non_code initializer_list non_code '}' {
      $$ = new PostfixExpressions();
      $$->push_back(new StructInitExpr($3, $9));
    }
  | '(' non_code type_name non_code ')' non_code '{' non_code initializer_list non_code ',' non_code '}' {
      $$ = new PostfixExpressions();
      $$->push_back(new StructInitExpr($3, $9));
    }
  ;

argument_expression_list
  : assignment_expression {
      $$ = new std::vector<Expression *>();
      $$->push_back($1);
    }
  | argument_expression_list non_code ',' non_code assignment_expression {
      check_internal_spacing($4, @4.first_line-1);
      $$ = $1;
      $$->push_back($5);
    }
  | argument_expression_list non_code ',' non_code type_specifier {
      /* TODO: Rowan should take a look at this to see if there's some way to 
      make sure that the type_specifier can be verified */
	}
  | argument_expression_list non_code ',' non_code type_specifier non_code pointer {
      /* TODO: Rowan should take a look at this to see if there's some way to 
      make sure that the type_specifier can be verifie*/
	}
  ;

unary_expression
  : postfix_expression {
      $$ = $1;
    }
  | INC_OP non_code unary_expression {
      $$ = new IncUnaryExpr($3);
    }
  | DEC_OP non_code unary_expression {
      $$ = new DecUnaryExpr($3);
    }
  | unary_operator non_code cast_expression {
      check_unary_data_ref_spacing($2, @1.first_line-1);
      $$ = new UnaryOpExpr($3, $1);
    }
  | SIZEOF non_code unary_expression {
      $$ = new SizeofExpr($3);
    }
  | SIZEOF non_code '(' non_code type_name non_code ')' {
      $$ = new SizeofExpr(new TypeExpression($5));
  }
  | ALIGNOF non_code '(' non_code type_name non_code ')' {
      // TODO handle alignment later
      $$ = NULL;
    }
  ;

unary_operator
  : '&' { $$ = UnaryOpExpr::Op::REFERENCE; }
  | '*' { $$ = UnaryOpExpr::Op::DEREFERENCE; }
  | '+' { $$ = UnaryOpExpr::Op::POSITIVE; }
  | '-' { $$ = UnaryOpExpr::Op::NEGATIVE; }
  | '~' { $$ = UnaryOpExpr::Op::BIT_NEGATION; }
  | '!' { $$ = UnaryOpExpr::Op::LOG_NEGATION; }
  ;

cast_expression
  : unary_expression {
      $$ = $1;
    }
  | '(' non_code type_name non_code ')' non_code cast_expression {
      $$ = new CastExpression($3, $7);
    }
  ;

multiplicative_operator
  : '*' { $$ = MultExpression::Op::MULT; }
  | '/' { $$ = MultExpression::Op::DIV; }
  | '%' { $$ = MultExpression::Op::MOD; }
  ;

multiplicative_expression
  : cast_expression {
      $$ = $1;
    }
  | multiplicative_expression non_code multiplicative_operator non_code cast_expression {
    check_space_arithmetic($2, $4, @2.first_line-1);
    $$ = new MultExpression($3, $1, $5);
  }
  ;

additive_operator
  : '+' { $$ = AddExpression::Op::ADD; }
  | '-' { $$ = AddExpression::Op::SUB; }
  ;

additive_expression
  : multiplicative_expression {
      $$ = $1;
    }
  | additive_expression non_code additive_operator non_code multiplicative_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new AddExpression($3, $1, $5);
    }
  ;

shift_operator
  : LEFT_OP { $$ = ShiftExpression::Op::LEFT; }
  | RIGHT_OP { $$ = ShiftExpression::Op::RIGHT; }
  ;

shift_expression
  : additive_expression {
      $$ = $1;
    }
  | shift_expression non_code shift_operator non_code additive_expression {
    check_space_arithmetic($2, $4, @2.first_line-1);
    $$ = new ShiftExpression($3, $1, $5);
  }
  ;

relational_operator
  : '<' { $$ = RelationalExpression::Op::LT; }
  | '>' { $$ = RelationalExpression::Op::GT; }
  | LE_OP { $$ = RelationalExpression::Op::LE; }
  | GE_OP { $$ = RelationalExpression::Op::GE; }

relational_expression
  : shift_expression {
      $$ = $1;
    }
  | relational_expression non_code relational_operator non_code shift_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new RelationalExpression($3, $1, $5);
    }
  ;

equality_operation
  : EQ_OP { $$ = EqualityExpression::Op::EQ; }
  | NE_OP { $$ = EqualityExpression::Op::NEQ; }
  ;

equality_expression
  : relational_expression {
      $$ = $1;
    }
  | equality_expression non_code equality_operation non_code relational_expression {
    check_space_arithmetic($2, $4, @2.first_line-1);
    $$ = new EqualityExpression($3, $1, $5);
  }
  ;

and_expression
  : equality_expression {
      $$ = $1;
    }
  | and_expression non_code '&' non_code equality_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new AndExpression($1, $5);
    }
  ;

exclusive_or_expression
  : and_expression {
      $$ = $1;
    }
  | exclusive_or_expression non_code '^' non_code and_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new XorExpression($1, $5);
    }
  ;

inclusive_or_expression
  : exclusive_or_expression {
      $$ = $1;
    }
  | inclusive_or_expression non_code '|' non_code exclusive_or_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new OrExpression($1, $5);
    }
  ;

logical_and_expression
  : inclusive_or_expression {
      $$ = $1;
    }
  | logical_and_expression non_code AND_OP non_code inclusive_or_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      check_sub_expr_parens<LogAndExpression>($1, $5, @1.first_line - 1);
      $$ = new LogAndExpression($1, $5);
    }
  ;

logical_or_expression
  : logical_and_expression {
      $$ = $1;
    }
  | logical_or_expression non_code OR_OP non_code logical_and_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      check_sub_expr_parens<LogOrExpression>($1, $5, @1.first_line - 1);
      $$ = new LogOrExpression($1, $5);
    }
  ;

conditional_expression
  : logical_or_expression {
      $$ = $1;
    }
  | logical_or_expression non_code '?' non_code expression non_code ':' non_code conditional_expression {
      $$ = new ConditionalExpression($1, $5, $9);
    }
  ;

assignment_expression
  : conditional_expression {
      $$ = $1;
    }
  | unary_expression non_code assignment_operator non_code assignment_expression {
      check_space_arithmetic($2, $4, @2.first_line-1);
      $$ = new AssignmentExpression($3, $1, $5);
    }
  ;

assignment_operator
  : '=' { $$ = AssignmentExpression::Op::ASSIGN; }
  | MUL_ASSIGN { $$ = AssignmentExpression::Op::MUL_ASSIGN; }
  | DIV_ASSIGN { $$ = AssignmentExpression::Op::DIV_ASSIGN; }
  | MOD_ASSIGN { $$ = AssignmentExpression::Op::MOD_ASSIGN; }
  | ADD_ASSIGN { $$ = AssignmentExpression::Op::ADD_ASSIGN; }
  | SUB_ASSIGN { $$ = AssignmentExpression::Op::SUB_ASSIGN; }
  | LEFT_ASSIGN { $$ = AssignmentExpression::Op::LEFT_ASSIGN; }
  | RIGHT_ASSIGN { $$ = AssignmentExpression::Op::RIGHT_ASSIGN; }
  | AND_ASSIGN { $$ = AssignmentExpression::Op::AND_ASSIGN; }
  | XOR_ASSIGN { $$ = AssignmentExpression::Op::XOR_ASSIGN; }
  | OR_ASSIGN { $$ = AssignmentExpression::Op::OR_ASSIGN; }
  ;

expression
  : assignment_expression {
      $$ = new ComaExpression($1);
    }
  | expression non_code ',' non_code assignment_expression {
      check_internal_spacing($4, @4.first_line-1);
      $$ = $1;
      $$->expressions.push_back($5);
    }
  | define {
    // TODO: Preprocessor Macros here
      //$$ = NULL;
    }
  | INCLUDE non_code STRING_LITERAL {
      //$$ = NULL;
    }
  | INCLUDE non_code GLOBAL_INCLUDE {
      //$$ = NULL;
    }
  | IFDEF non_code IDENTIFIER {
      //$$ = NULL;
    }
  | IFDEF non_code I_CONSTANT {
      //$$ = NULL;
    }
  | IFNDEF non_code IDENTIFIER {
      //$$ = NULL;
    }
  | IFNDEF non_code I_CONSTANT {
      //$$ = NULL;
    }
  | ENDIF {
      //$$ = NULL;
    }
  ;

constant_expression
  : conditional_expression {	/* with constraints */
      $$ = $1;
    }
  ;

declaration
  /* Defines just a type */
  : declaration_specifiers non_code ';' {
      $$ = new Declaration($1);
    }
  | declaration_specifiers non_code init_declarator_list non_code ';' {
      $$ = new Declaration($1, $3);
      bool external = false;

      // TODO Connor Probably could clean this code up v
      for (auto specifier : *$1) {
        if (specifier->spec == DeclarationSpecifier::Spec::EXTERN) {
          external = true;
          break;
        }
      }

      // Bind newly defined types in the file.
      for (auto specifier : *$1) {
        if (specifier->spec == DeclarationSpecifier::Spec::TYPEDEF) {
          for (auto init_decl : *($3)) {
            defined_types.insert(init_decl->declarator->name);
          }
        }
      }

      for (auto init_decl : *($3)) {
        auto decls = init_decl->declarator->postfix_declarators;

        if (decls->size() != 2 ||
          !dynamic_cast<FunctionParamDeclarator *>((*decls)[1])) {


          if (!init_decl->has_assignment() && !external) {
            if (decls->size() < 2 || !dynamic_cast<ArrayDeclarator *>((*decls)[1])) {
              error_list.emplace_back(Rule::R_12_B, "\"" + init_decl->declarator->name +
                "\": was not initialized",
                @1.first_line - 1);
            }
          }
        }
      }
      // TODO Connor Probably could clean this code up ^

      int count = 0;
      // TODO do not count ++ and -- as assignments in this count
      // Should probably dynamic cast to all 4 different types of ++ and --
      // and check that all of them are null. Then we can increase count
      if ($3 != NULL) {
        for (auto* dec : *($3)) {
          if (dec != NULL && dec->initializer != NULL) {
            AssignmentInitializer *temp = (dynamic_cast<AssignmentInitializer *> (dec->initializer));

            if (temp != NULL && temp->expr != NULL) {
              count += temp->expr->check_assignments_in_expr();
            }
          }

          if (dec != NULL && dec->has_assignment()) {
            count++;
          }
        }
      }

      if (count > 1) {
        error_list.emplace_back(Rule::R_11_C,
          "Cannot have more than one assignment in an expression",
          @1.first_line - 1);
      }
    }
  /* Static assertion */
  | static_assert_declaration {
      // TODO handle static asserts
      $$ = NULL;
    }
  ;

declaration_specifiers
  : storage_class_specifier non_code declaration_specifiers {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | storage_class_specifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  | type_specifier non_code declaration_specifiers {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | type_specifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  | type_qualifier non_code declaration_specifiers {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | type_qualifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  | function_specifier non_code declaration_specifiers {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | function_specifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  | alignment_specifier non_code declaration_specifiers {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | alignment_specifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  ;

init_declarator_list
  : init_declarator {
      $$ = new std::vector<InitDeclarator *>();
      $$->push_back($1);
    }
  | init_declarator_list non_code ',' non_code init_declarator {
      // Check
      $$ = $1;
      $$->push_back($5);

      error_list.emplace_back(Rule::R_12_A,
        "Place each variable initialization on its own line",
        @1.first_line);
      delete $2;
      delete $4;
    }
  ;

init_declarator
  : declarator non_code '=' non_code initializer {
    $$ = new InitDeclarator($1, $5, true);

        std::vector<Error> errors;
    variable_list.emplace_back($1->name);
    if (in_function) {
      errors = check_local_variable($1);
    } else {
      errors = check_global_variable($1);
    }
    error_list.insert(error_list.end(), errors.begin(), errors.end());

    delete $2;
    delete $4;
  }
  | declarator {
    $$ = new InitDeclarator($1, NULL, false);
    // Check if the declarator is a function prototype
    auto decls = $1->postfix_declarators;

    // Perform variable checks, don't check function prototypes
    if (decls->size() != 2 ||
        !dynamic_cast<FunctionParamDeclarator *>((*decls)[1])) {

      // Check the variable name against the correct rules depending on if the
      // variable is a local or global variable
      std::vector<Error> errors;
      variable_list.emplace_back($1->name);
      if (in_function) {
        errors = check_local_variable($1);
      } else {
        errors = check_global_variable($1);
      }
      error_list.insert(error_list.end(), errors.begin(), errors.end());

      // Check that the variable is being initialized only if it is not an array
      /*
      if (decls->size() < 2 ||
          !dynamic_cast<ArrayDeclarator *>((*decls)[1])) {
        error_list.emplace_back(Rule::R_12_B, "\"" + $1->name +
          "\": was not initialized",
          @1.first_line - 1);
      }
      */
    }
  }
  ;

storage_class_specifier
  : TYPEDEF {/* identifiers must be flagged as TYPEDEF_NAME */
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::TYPEDEF);
    }
  | EXTERN {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::EXTERN);
    }
  | STATIC {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::STATIC);
    }
  | THREAD_LOCAL {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::THREAD_LOCAL);
    }
  | AUTO {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::AUTO);
    }
  | REGISTER {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::REGISTER);
    }
  ;

type_specifier
  : VOID {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::VOID);
    }
  | CHAR {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::CHAR);
    }
  | SHORT {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::SHORT);
    }
  | INT {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::INT);
    }
  | LONG {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::LONG);
    }
  | FLOAT {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::FLOAT);
    }
  | DOUBLE {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::DOUBLE);
    }
  | SIGNED {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::SIGNED);
    }
  | UNSIGNED {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::UNSIGNED);
    }
  | BOOL {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::BOOL);
    }
  | COMPLEX {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::COMPLEX);
    }
  | IMAGINARY {	  	/* non-mandated extension */
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::IMAGINARY);
    }
  | atomic_type_specifier {
      // TODO handle atomic types
      $$ = NULL;
    }
  | struct_or_union_specifier {
      $$ = $1;
    }
  | enum_specifier {
      $$ = $1;
    }
  | TYPEDEF_NAME {		/* after it has been defined as such */
      $$ = new TypeDefSpecifier($1);
    }
  ;

struct_or_union_specifier
  : struct_or_union non_code '{' non_code struct_declaration_list non_code '}' {
      $$ = new StructSpecifier($1, NULL, $5);
    }
  | struct_or_union non_code IDENTIFIER non_code '{' non_code struct_declaration_list non_code '}' {
      $$ = new StructSpecifier($1, new std::string($3), $7);
    }
  | struct_or_union non_code IDENTIFIER {
      $$ = new StructSpecifier($1, new std::string($3), NULL);
    }
  | struct_or_union non_code TYPEDEF_NAME non_code '{' non_code struct_declaration_list non_code '}' {
      $$ = new StructSpecifier($1, new std::string($3), $7);
    }
  | struct_or_union non_code TYPEDEF_NAME {
      $$ = new StructSpecifier($1, new std::string($3), NULL);
    }
  ;

struct_or_union
  : STRUCT {
      $$ = StructSpecifier::Type::STRUCT;
    }
  | UNION {
      $$ = StructSpecifier::Type::UNION;
    }
  ;

struct_declaration_list
  : struct_declaration {
      $$ = new std::vector<StructDeclaration *>();
      $$->push_back($1);
    }
  | struct_declaration_list non_code struct_declaration {
      $$ = $1;
      $$->push_back($3);
    }
  ;

struct_declaration
  : specifier_qualifier_list non_code ';' { /* for anonymous struct/union */
      $$ = new StructDeclaration($1, NULL);
    }
  | specifier_qualifier_list non_code struct_declarator_list non_code ';' {
      $$ = new StructDeclaration($1, $3);
    }
  | static_assert_declaration {
      // TODO handle static asserts
      $$ = NULL;
    }
  ;

specifier_qualifier_list
  : type_specifier non_code specifier_qualifier_list {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | type_specifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  | type_qualifier non_code specifier_qualifier_list {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | type_qualifier {
      $$ = new std::vector<DeclarationSpecifier *>();
      $$->push_back($1);
    }
  ;

type_qualifier_list
  : type_qualifier non_code type_qualifier_list {
      $$ = $3;
      $$->insert($$->begin(), $1);
    }
  | type_qualifier {
      $$ = new std::vector<DeclarationSpecifier *>;
      $$->push_back($1);
    }
  ;

struct_declarator_list
  : struct_declarator {
      $$ = new std::vector<StructDeclarator *>();
      $$->push_back($1);
    }
  | struct_declarator_list non_code ',' non_code struct_declarator {
      $$ = $1;
      $$->push_back($5);
    }
  ;

struct_declarator
  : ':' non_code constant_expression {
      $$ = new StructDeclarator(NULL, $3);
    }
  | declarator non_code ':' non_code constant_expression {
      $$ = new StructDeclarator($1, $5);
    }
  | declarator {
      $$ = new StructDeclarator($1, NULL);
    }
  ;

enum_specifier
  : ENUM non_code '{' non_code enumerator_list non_code '}' {
      $$ = new EnumerationSpecifier(NULL, $5);
    }
  | ENUM non_code '{' non_code enumerator_list non_code ',' non_code '}' {
      $$ = new EnumerationSpecifier(NULL, $5);
    }
  | ENUM non_code IDENTIFIER non_code '{' non_code enumerator_list non_code '}' {
      $$ = new EnumerationSpecifier(new std::string($3), $7);
    }
  | ENUM non_code IDENTIFIER non_code '{' non_code enumerator_list non_code ',' non_code '}' {
      $$ = new EnumerationSpecifier(new std::string($3), $7);
    }
  | ENUM non_code IDENTIFIER {
      $$ = new EnumerationSpecifier(new std::string($3), NULL);
    }
  // TODO Added by CONNOR, totally a hack to get typedef struct name {...} name to work
  | ENUM non_code TYPEDEF_NAME non_code '{' non_code enumerator_list non_code '}' {
      $$ = new EnumerationSpecifier(new std::string($3), $7);
    }
  | ENUM non_code TYPEDEF_NAME non_code '{' non_code enumerator_list non_code ',' non_code '}' {
      $$ = new EnumerationSpecifier(new std::string($3), $7);
    }
  | ENUM non_code TYPEDEF_NAME {
      $$ = new EnumerationSpecifier(new std::string($3), NULL);
    }
  // TODO Added by CONNOR

  ;

enumerator_list
  : enumerator {
      $$ = new std::vector<Enumerator *>();
      $$->push_back($1);
    }
  | enumerator_list non_code ',' non_code enumerator {
      $$ = $1;
      $$->push_back($5);
    }
  ;

enumerator	/* identifiers must be flagged as ENUMERATION_CONSTANT */
  : enumeration_constant non_code '=' non_code constant_expression {
      $$ = new Enumerator($1, $5);
    }
  | enumeration_constant {
      $$ = new Enumerator($1, NULL);
    }
  ;

atomic_type_specifier
  : ATOMIC non_code '(' non_code type_name non_code ')'
  ;

type_qualifier
  : CONST {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::CONST);
    }
  | RESTRICT {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::RESTRICT);
    }
  | VOLATILE {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::VOLATILE);
    }
  | ATOMIC {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::ATOMIC);
    }
  ;

function_specifier
  : INLINE {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::INLINE);
    }
  | NORETURN {
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::NORETURN);
    }
  ;

alignment_specifier
  : ALIGNAS non_code '(' non_code type_name non_code ')' {
      // TODO maybe actually do something with this, but how common is this?
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::ALIGNAS);
    }
  | ALIGNAS non_code '(' non_code constant_expression non_code ')' {
      // TODO maybe actually do something with this, but how common is this?
      $$ = new DeclarationSpecifier(DeclarationSpecifier::Spec::ALIGNAS);
    }
  ;

declarator
  : pointer non_code direct_declarator {
      //$$ = $3;
      $$ = new Declarator($3, $1, @3.first_line);
    }
  | direct_declarator {
      $$ = new Declarator($1, NULL, @1.first_line);
    }
  ;

direct_declarator
  : IDENTIFIER {
      $$ = new std::vector<PostfixDeclarator *>();
      $$->insert($$->begin(), new IdentifierDeclarator($1));
    }
  | '(' non_code declarator non_code ')' {
      $$ = new std::vector<PostfixDeclarator *>();
      $$->push_back(new FunctionPointerDeclarator($3));
    }
  | direct_declarator non_code array_declarator {
      $$ = $1;
      $$->push_back($3);
    }
  | direct_declarator non_code function_param_declarator {
      $$ = $1;

      if ($2->contains_tabs || $2->contains_spaces || $2->contains_newlines || $2->contains_comments) {
        error_list.emplace_back(Rule::R_3_F, "Cannot put space between function name and parentheses preceding argument list.", @1.first_line - 1);
      }

      $$->push_back($3);
    }
  ;

pointer
  : '*' non_code type_qualifier_list pointer {
      $$ = $4;
      $$->qualifiers->push_back($3);
    }
  | '*' non_code type_qualifier_list {
      $$ = new Pointer(new std::vector<std::vector<DeclarationSpecifier *> *>());
      $$->qualifiers->push_back($3);
    }
  | '*' non_code pointer {
      $$ = $3;
      $$->qualifiers->push_back(new std::vector<DeclarationSpecifier *>());
    }
  | '*' {
      $$ = new Pointer(new std::vector<std::vector<DeclarationSpecifier *> *>());
      $$->qualifiers->push_back(new std::vector<DeclarationSpecifier *>());
    }
  ;

parameter_type_list
  : parameter_list non_code ',' non_code ELLIPSIS {
      // TODO handle varargs functions

      check_internal_spacing($4, @4.first_line-1);

      $$ = $1;
    }
  | parameter_list {
      $$ = $1;
    }
  ;

parameter_list
  : parameter_declaration {
      $$ = new std::vector<ParameterDeclaration *>();
      $$->push_back($1);
    }
  | parameter_list non_code ',' non_code parameter_declaration {
      check_internal_spacing($4, @4.first_line-1);

      $$ = $1;
      $$->push_back($5);
    }
  ;

parameter_declaration
  : declaration_specifiers non_code declarator {
      // Make sure there is a name in the declarator
      if (!$3->abstract) {
        // Check that function parameters follow the rules for local variables
        std::vector<Error> errors = check_local_variable($3);
        error_list.insert(error_list.end(), errors.begin(), errors.end());
      }

      $$ = new ParameterDeclaration($1, $3);
    }
  | declaration_specifiers non_code abstract_declarator {
      $$ = new ParameterDeclaration($1, $3);
    }
  | declaration_specifiers {
      $$ = new ParameterDeclaration($1, NULL);
    }
  ;

identifier_list
  : IDENTIFIER {
      $$ = new std::vector<std::string>();
      $$->push_back($1);
    }
  | identifier_list non_code ',' non_code IDENTIFIER {
      check_internal_spacing($4, @4.first_line-1);
      $$ = $1;
      $$->push_back($5);
    }
  ;

type_name
  : specifier_qualifier_list non_code abstract_declarator {
      $$ = new TypeName($1, $3);
    }
  | specifier_qualifier_list {
      $$ = new TypeName($1, NULL);
    }
  ;

abstract_declarator
  : pointer non_code direct_abstract_declarator {
    $$ = new Declarator($3, $1, @3.first_line);
  }
  | pointer {
    $$ = new Declarator(NULL, $1, @1.first_line);
  }
  | direct_abstract_declarator {
    $$ = new Declarator($1, NULL, @1.first_line);
  }
  ;

array_declarator
  : '[' non_code ']' {
      $$ = new ArrayDeclarator(false, NULL, NULL);
    }
  | '[' non_code '*' non_code ']' {
      $$ = new ArrayDeclarator(false, NULL, NULL);
    }
  | '[' non_code STATIC non_code type_qualifier_list non_code assignment_expression non_code ']' {
      $$ = new ArrayDeclarator(true, $5, $7);
    }
  | '[' non_code STATIC non_code assignment_expression non_code ']' {
      $$ = new ArrayDeclarator(true, NULL, $5);
    }
  | '[' non_code type_qualifier_list non_code STATIC non_code assignment_expression non_code ']' {
      $$ = new ArrayDeclarator(false, $3, $7);
    }
  | '[' non_code type_qualifier_list non_code assignment_expression ']' {
      $$ = new ArrayDeclarator(true, $3, $5);
    }
  | '[' non_code type_qualifier_list non_code ']' {
      $$ = new ArrayDeclarator(false, $3, NULL);
    }
  | '[' non_code assignment_expression non_code ']' {
      $$ = new ArrayDeclarator(false, NULL, $3);
    }
  ;

function_param_declarator
  : '(' non_code ')' {
      $$ = new FunctionParamDeclarator();
    }
  | '(' non_code parameter_type_list non_code ')' {
      $$ = new FunctionParamDeclarator($3);
    }
  | '(' non_code identifier_list non_code ')' {
      $$ = new FunctionParamDeclarator($3);
    }
  ;

direct_abstract_declarator
  : '(' non_code abstract_declarator non_code ')' {
      // TODO extract abstract declarator
      $$ = new std::vector<PostfixDeclarator *>();
      $$->push_back(new FunctionPointerDeclarator($3));
    }
  | array_declarator {
      $$ = new std::vector<PostfixDeclarator *>();
      $$->push_back($1);
    }
  | direct_abstract_declarator non_code array_declarator {
      $$->push_back($3);
    }
  | function_param_declarator {
      $$ = new std::vector<PostfixDeclarator *>();
      $$->push_back($1);
    }
  | direct_abstract_declarator non_code function_param_declarator {
      $$->push_back($3);
    }
  ;

initializer
  : '{' non_code initializer_list non_code '}' {
      $$ = new NestedInitializer($3);
    }
  | '{' non_code initializer_list non_code ',' non_code '}' {
      $$ = new NestedInitializer($3);
    }
  | assignment_expression {
      $$ = new AssignmentInitializer($1);
    }
  | '{' non_code '}' {
      $$ = new NonISOEmptyInitializer();
    }
  ;

initializer_list
  : designation non_code initializer {
      $$ = new std::vector<std::tuple<std::vector<Designator *> *, Initializer *>>();
      $$->emplace_back($1, $3);
    }
  | initializer {
      $$ = new std::vector<std::tuple<std::vector<Designator *> *, Initializer *>>();
      $$->emplace_back((std::vector<Designator *> *)NULL, $1);
    }
  | initializer_list non_code ',' non_code designation non_code initializer {
      check_internal_spacing($4, @4.first_line-1);
      $$ = $1;
      $$->emplace_back($5, $7);
    }
  | initializer_list non_code ',' non_code initializer {
      check_internal_spacing($4, @4.first_line-1);
      $$ = $1;
      $$->emplace_back((std::vector<Designator *> *)NULL, $5);
    }
  ;

designation
  : designator_list non_code '=' {
      $$ = $1;
    }
  ;

designator_list
  : designator {
      $$ = new std::vector<Designator *>();
      $$->push_back($1);
    }
  | designator_list non_code designator {
      $$ = $1;
      $$->push_back($3);
    }
  ;

designator
  : '[' non_code constant_expression non_code ']' {
      $$ = new ArrayDesignator($3);
    }
  | '.' non_code IDENTIFIER {
      $$ = new StructDesignator($3);
    }
  ;

static_assert_declaration
  : STATIC_ASSERT non_code '(' non_code constant_expression non_code ',' non_code STRING_LITERAL non_code ')' non_code ';' {
      check_internal_spacing($6, @6.first_line-1);
    }
  ;

statement
  : labeled_statement {
      $$ = $1;
    }
  | compound_statement {
      $$ = $1;
    }
  | expression_statement {
      // TODO: Null check here
      $$ = $1;
    }
  | selection_statement {
      $$ = $1;
    }
  | iteration_statement {
      $$ = $1;
    }
  | jump_statement {
      $$ = $1;
    }
  ;

labeled_statement
  : IDENTIFIER non_code ':' non_code statement {
      $$ = new GotoLabelStatement($1, $5);
    }
  | CASE non_code constant_expression non_code ':' non_code statement {
      $$ = new CaseLabelStatement($3, $7, $6);
    }
  | DEFAULT non_code ':' non_code statement {
      $$ = new DefaultLabelStatement($5);
    }
  ;

compound_statement
  : '{' non_code '}' {
      $$ = new CompoundStatement(new std::tuple(new std::vector<Statement_ *>(), new std::vector<NonCode *>({$2})));
    }
  | '{' non_code block_item_list non_code '}' {
      std::get<1>(*$3)->push_back($4);
      std::get<1>(*$3)->insert(std::get<1>(*$3)->begin(), $2);
      $$ = new CompoundStatement($3);
    }
  ;

block_item_list
  : block_item {
      auto *block_item_statements = new std::vector<Statement_ *>;
      auto *block_item_non_codes = new std::vector<NonCode *>;
      $$ = new std::tuple(block_item_statements, block_item_non_codes);
      std::get<0>(*$$)->push_back($1);
    }
  | block_item_list non_code block_item {
      $$ = $1;
      std::get<0>(*$$)->push_back($3);
      std::get<1>(*$$)->push_back($2);
      //$$->push_back($3);
    }
  ;

block_item
  : declaration {
      $$ = $1;
    }
  | statement {
      $$ = $1;
    }
  | define {
      $$ = $1;
    }
  | undefine {
      $$ = $1;
	}
  ;

expression_statement
  : ';' { // TODO: Fix by CONNOR newest
      $$ = new ExpressionStatement(NULL);
    }
  | expression non_code ';' {
      // TODO: Added by CONNOR
      if ($1 == NULL) {
        $$ = NULL;
      } else {
        if ($1->check_assignments_in_expr() > 1) {
          error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
        }
        $1->check_function_returns(functions_to_check);
        $$ = new ExpressionStatement($1);
      }
    }
  ;

selection_statement
  : IF non_code '(' non_code expression non_code ')' non_code statement non_code ELSE non_code statement {
    if ($5->check_assignments_in_expr() > 1) {
      error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
    }

    check_control_flow_spacing($2, @2.first_line-1);
    $$ = new IfStatement($5, $9, $13, $8);
  }
  | IF non_code '(' non_code expression non_code ')' non_code statement {
    if ($5->check_assignments_in_expr() > 1) {
      error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
    }

    check_control_flow_spacing($2, @2.first_line-1);
    $$ = new IfStatement($5, $9, NULL, $8);
  }
  | SWITCH non_code '(' non_code expression non_code ')' non_code statement {
    if ($5->check_assignments_in_expr() > 1) {
      error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
    }

    check_control_flow_spacing($2, @2.first_line-1);
    $$ = new CaseStatement($5, $9);
  }
  ;

iteration_statement
  : WHILE non_code '(' non_code expression non_code ')' non_code statement {
    if ($5->check_assignments_in_expr() > 1) {
      error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
    }

    check_control_flow_spacing($2, @2.first_line-1);
    $$ = new WhileStatement($5, $9, WhileStatement::Type::WHILE, $8);
    delete $2;
    delete $6;
  }
  | DO non_code statement non_code WHILE non_code '(' non_code expression non_code ')' non_code ';' {
    if ($9->check_assignments_in_expr() > 1) {
      error_list.emplace_back(Rule::R_11_C, "Cannot have more than one assignment per line.", @1.first_line - 1);
    }

    check_control_flow_spacing($2, @2.first_line-1);
    check_control_flow_spacing($4, @4.first_line-1);
    check_do_while($4, @5.first_line - 1);
    check_control_flow_spacing($6, @6.first_line-1);
    $$ = new WhileStatement($9, $3, WhileStatement::Type::DO_WHILE, $2);
  }
  | FOR non_code '(' non_code expression_statement non_code expression_statement non_code ')' non_code statement {
    check_control_flow_spacing($2, @6.first_line-1);
    $$ = new ForStatement($5, static_cast<ExpressionStatement *>($7)->expr, NULL, $11, $10);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code expression_statement non_code expression_statement non_code expression non_code ')' non_code statement {
    check_control_flow_spacing($2, @2.first_line-1);
    check_internal_spacing($6, @6.first_line-1);
    check_internal_spacing($8, @8.first_line-1);
    $$ = new ForStatement($5, static_cast<ExpressionStatement *>($7)->expr, $9, $13, $12);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code declaration non_code expression_statement non_code ')' non_code statement {
    check_control_flow_spacing($2, @2.first_line-1);
    check_internal_spacing($6, @6.first_line-1);
    check_internal_spacing($8, @8.first_line-1);
    // TODO handle declaration
    $$ = new ForStatement(NULL, static_cast<ExpressionStatement *>($7)->expr, NULL, $11, $10);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code declaration non_code expression_statement non_code expression non_code ')' non_code statement {
    check_control_flow_spacing($2, @2.first_line-1);
    check_internal_spacing($6, @6.first_line-1);
    check_internal_spacing($8, @8.first_line-1);
    // TODO handle declaration
    $$ = new ForStatement(NULL, static_cast<ExpressionStatement *>($7)->expr, $9, $13, $12);
    delete $2;
    // TODO add more indentation between statements
  }
  ;

jump_statement
  : GOTO non_code IDENTIFIER non_code ';' {
      $$ = new GotoStatement($3);
      error_list.emplace_back(Rule::R_11_D, "GOTO statements are forbidden",
        @1.first_line - 1);
    }
  | CONTINUE non_code ';' {
      $$ = new JumpStatement(JumpStatement::Type::CONTINUE);
    }
  | BREAK non_code ';' {
      $$ = new JumpStatement(JumpStatement::Type::BREAK);
    }
  | RETURN non_code ';' {
      $$ = new ReturnStatement(NULL);
    }
  | RETURN non_code expression non_code ';' {
      $$ = new ReturnStatement($3);
    }
  ;

translation_unit_no_trailing_noncode
  : {
      // Create a new translation unit
      tu = new TranslationUnit();
      $$ = tu;
    }
  | translation_unit_no_trailing_noncode non_code external_declaration {
      // Add the new declaration to the current translation unit
      $$ = $1->add_non_code($2)->add_declaration($3);
    }
  ;

translation_unit
  : translation_unit_no_trailing_noncode non_code {
      $$ = $1->add_non_code($2);
    }
  ;

define
  : DEFINE_ID DEFINE_BODY {
      define_list.emplace_back(DefineType::DEFINE, std::string($1), @1.first_line-1);
      check_constant_name(std::string($1), @1.first_line-1);
      char * body = $2;
      body[strlen(body)-1] = '\0';
      check_constant_body(body, @1.first_line-1);

      $$ = new PoundDefine($1, body);
    }
  ;

undefine
  : DEFINE_ID {
		define_list.emplace_back(DefineType::UNDEF, std::string($1), @1.first_line-1);
		check_constant_name(std::string($1), @1.first_line-1);
		$$ = new PoundDefine($1, "");
	}
  ;

external_declaration
  : function_definition {
      statement_list.emplace_back(StatementType::OTHER);
      check_function_length(@1.first_line - 1, @1.last_line - 1);

      $$ = $1;
    }
  | declaration {
      statement_list.emplace_back(StatementType::OTHER);

      $$ = $1;
    }
  | define {
      $$ = $1;
    }
  | INCLUDE non_code STRING_LITERAL {
      std::size_t len = strlen($3);
      while ($3[len-1] == '\n') {
        $3[len-1] = '\0';
        len--;
      }
      include_list.emplace_back(true, $3, @1.first_line-1);
      free($2);

      $$ = new PoundInclude($3+1, true);
    }
  | INCLUDE non_code GLOBAL_INCLUDE {
      include_list.emplace_back(false, $3, @1.first_line-1);
      delete $2;

      $$ = new PoundInclude($3, false);
    }
  | IFDEF non_code IDENTIFIER {
      delete $2;
      define_list.emplace_back(DefineType::IFDEF, $3, @1.first_line-1);

      // TODO handle int constants
      $$ = new PoundIfDef($3);
    }
  | IFDEF non_code I_CONSTANT {
      delete $2;
      define_list.emplace_back(DefineType::IFDEF, "TODO", @1.first_line-1);

      // TODO handle int constants
      $$ = new PoundIfDef("TODO");
    }
  | IFNDEF non_code IDENTIFIER {
      delete $2;
      define_list.emplace_back(DefineType::IFNDEF, $3, @1.first_line-1);

      // TODO handle int constants
      $$ = new PoundIfNDef($3);
    }
  | IFNDEF non_code I_CONSTANT {
      delete $2;
      define_list.emplace_back(DefineType::IFNDEF, "TODO", @1.first_line-1);

      // TODO handle int constants
      $$ = new PoundIfNDef("TODO");
    }
  | ENDIF {
      define_list.emplace_back(DefineType::ENDIF, "", @1.first_line-1);

      $$ = new PoundEndIf();
    }
  ;

function_definition
  : declaration_specifiers non_code declarator non_code declaration_list {
      in_function = true;
    } non_code compound_statement {
      in_function = false;

      $$ = new FunctionDefinition($1, $3, $5, $8);
    }
  | declaration_specifiers non_code declarator {
      in_function = true;
    } non_code compound_statement {
      in_function = false;
      delete $2;
      delete $5;

      $$ = new FunctionDefinition($1, $3, NULL, $6);
    }
  ;

declaration_list
  : declaration {
      $$ = new std::vector<Declaration *>();
      $$->push_back($1);
    }
  | declaration_list non_code declaration {
      $$ = $1;
      $$->push_back($3);
    }
  ;

non_code
  : non_code_list {
      $1->add_lines(@1.first_line, @1.last_line);
    }

non_code_list
  : NON_CODE {
      check_comment_besides_code($1, @1.first_line - 1);
      $$ = $1;
      for (auto& comment : $$->comments) {
        comment_list.emplace_back(comment);
      }
    }
  | /* empty */ {
      $$ = new NonCode();
    }
  ;

%%
#include <stdio.h>
#include "y.tab.hh"

bool in_function = false;
int better_lineno;

int yyerror(struct YYLTYPE * yylloc_param, const char *s) {
    printf("*** Lexical Error %s %d.%d-%d.%d\n", s,
         yylloc_param->first_line, yylloc_param->first_column,
         yylloc_param->last_line, yylloc_param->last_column);
    printf("If you are seeing this error make sure that your program compiles"
           " successfully, before submitting a bug report\n");
    exit(1);
}
