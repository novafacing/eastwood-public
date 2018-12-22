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

  #include "y.tab.hh"
//  #include "lex.yy.hh"

  extern bool in_function;
  extern int better_lineno;
}

%glr-parser
%locations
%define api.pure

%union
{
  char * chars;
  Declarator * declarator;
  Indent * indent;
  Type * type;
  TranslationUnit * translation_unit;
  ExternalDeclaration * external_declaration;
  Declaration * declaration;
  FunctionDefinition * function_definition;
}

%token  <chars> IDENTIFIER GLOBAL_INCLUDE STRING_LITERAL DEFINE_ID DEFINE_BODY SL_COMMENT ML_COMMENT
%token  INCLUDE DEFINE ENDIF IFDEF IFNDEF
%token  I_CONSTANT F_CONSTANT FUNC_NAME SIZEOF
%token	PTR_OP INC_OP DEC_OP LEFT_OP RIGHT_OP LE_OP GE_OP EQ_OP NE_OP
%token	AND_OP OR_OP MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN ADD_ASSIGN
%token	SUB_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN AND_ASSIGN
%token	XOR_ASSIGN OR_ASSIGN
%token	TYPEDEF_NAME ENUMERATION_CONSTANT

%token	TYPEDEF EXTERN STATIC AUTO REGISTER INLINE
%token	CONST RESTRICT VOLATILE
%token	BOOL CHAR SHORT INT LONG SIGNED UNSIGNED FLOAT DOUBLE VOID
%token	COMPLEX IMAGINARY 
%token	STRUCT UNION ENUM ELLIPSIS

%token	CASE DEFAULT IF ELSE SWITCH WHILE DO FOR GOTO CONTINUE BREAK RETURN

%token	ALIGNAS ALIGNOF ATOMIC GENERIC NORETURN STATIC_ASSERT THREAD_LOCAL

%token	SPACE TAB

%type <declaration> declaration
%type <function_definition> function_definition
%type <declarator> direct_declarator
%type <declarator> declarator
%type <indent> non_code
%type <translation_unit> translation_unit
%type <external_declaration> external_declaration

%start translation_unit
%%

primary_expression
  : IDENTIFIER
  | constant
  | string
  | '(' non_code expression non_code ')'
  | generic_selection
  ;

constant
  : I_CONSTANT		/* includes character_constant */
  | F_CONSTANT
  | ENUMERATION_CONSTANT	/* after it has been defined as such */
  ;

enumeration_constant		/* before it has been defined as such */
  : IDENTIFIER
  ;

string
  : STRING_LITERAL
  | FUNC_NAME
  ;

generic_selection
  : GENERIC non_code '(' non_code assignment_expression non_code ',' non_code generic_assoc_list non_code ')'
  ;

generic_assoc_list
  : generic_association
  | generic_assoc_list non_code ',' non_code generic_association
  ;

generic_association
  : type_name non_code ':' non_code assignment_expression
  | DEFAULT non_code ':' non_code assignment_expression
  ;

postfix_expression
  : primary_expression
  | postfix_expression non_code '[' non_code expression non_code ']'
  | postfix_expression non_code '(' non_code ')'
  | postfix_expression non_code '(' non_code argument_expression_list non_code ')'
  | postfix_expression non_code '.' non_code IDENTIFIER
  | postfix_expression non_code PTR_OP non_code IDENTIFIER
  | postfix_expression non_code INC_OP
  | postfix_expression non_code DEC_OP
  | '(' non_code type_name non_code ')' non_code '{' non_code initializer_list non_code '}'
  | '(' non_code type_name non_code ')' non_code '{' non_code initializer_list non_code ',' non_code '}'
  ;

argument_expression_list
  : assignment_expression
  | argument_expression_list non_code ',' non_code assignment_expression
  ;

unary_expression
  : postfix_expression
  | INC_OP non_code unary_expression
  | DEC_OP non_code unary_expression
  | unary_operator non_code cast_expression
  | SIZEOF non_code unary_expression {
      //| SIZEOF non_code '(' non_code type_name non_code ')'
    }
  | ALIGNOF non_code '(' non_code type_name non_code ')'
  ;

unary_operator
  : '&'
  | '*'
  | '+'
  | '-'
  | '~'
  | '!'
  ;

cast_expression
  : unary_expression
  | '(' non_code type_name non_code ')' non_code cast_expression
  ;

multiplicative_expression
  : cast_expression
  | multiplicative_expression non_code '*' non_code cast_expression {
    check_space_arithmetic($2, $4);
  }
  | multiplicative_expression non_code '/' non_code cast_expression {
    check_space_arithmetic($2, $4);
  }
  | multiplicative_expression non_code '%' non_code cast_expression {
    check_space_arithmetic($2, $4);
  }
  ;

additive_expression
  : multiplicative_expression
  | additive_expression non_code '+' non_code multiplicative_expression {
    check_space_arithmetic($2, $4);
  }
  | additive_expression non_code '-' non_code multiplicative_expression {
    check_space_arithmetic($2, $4);
  }
  ;

shift_expression
  : additive_expression
  | shift_expression non_code LEFT_OP non_code additive_expression {
    check_space_arithmetic($2, $4);
  }
  | shift_expression non_code RIGHT_OP non_code additive_expression {
    check_space_arithmetic($2, $4);
  }
  ;

relational_expression
  : shift_expression
  | relational_expression non_code '<' non_code shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression non_code '>' non_code shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression non_code LE_OP non_code shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression non_code GE_OP non_code shift_expression {
    check_space_arithmetic($2, $4);
  }
  ;

equality_expression
  : relational_expression
  | equality_expression non_code EQ_OP non_code relational_expression {
    check_space_arithmetic($2, $4);
  }
  | equality_expression non_code NE_OP non_code relational_expression {
    check_space_arithmetic($2, $4);
  }
  ;

and_expression
  : equality_expression
  | and_expression non_code '&' non_code equality_expression {
    check_space_arithmetic($2, $4);
  }
  ;

exclusive_or_expression
  : and_expression
  | exclusive_or_expression non_code '^' non_code and_expression {
    check_space_arithmetic($2, $4);
  }
  ;

inclusive_or_expression
  : exclusive_or_expression
  | inclusive_or_expression non_code '|' non_code exclusive_or_expression {
    check_space_arithmetic($2, $4);
  }
  ;

logical_and_expression
  : inclusive_or_expression
  | logical_and_expression non_code AND_OP non_code inclusive_or_expression {
    check_space_arithmetic($2, $4);
  }
  ;

logical_or_expression
  : logical_and_expression
  | logical_or_expression non_code OR_OP non_code logical_and_expression {
    check_space_arithmetic($2, $4);
  }
  ;

conditional_expression
  : logical_or_expression
  | logical_or_expression non_code '?' non_code expression non_code ':' non_code conditional_expression
  ;

assignment_expression
  : conditional_expression
  | unary_expression non_code assignment_operator non_code assignment_expression {
    check_space_arithmetic($2, $4);
  }
  ;

assignment_operator
  : '='
  | MUL_ASSIGN
  | DIV_ASSIGN
  | MOD_ASSIGN
  | ADD_ASSIGN
  | SUB_ASSIGN
  | LEFT_ASSIGN
  | RIGHT_ASSIGN
  | AND_ASSIGN
  | XOR_ASSIGN
  | OR_ASSIGN
  ;

expression
  : assignment_expression
  | expression non_code ',' non_code assignment_expression
  ;

constant_expression
  : conditional_expression	/* with constraints */
  ;

declaration
  /* Defines just a type */
  : declaration_specifiers non_code ';' {
      $$ = new Declaration();
    }
  | declaration_specifiers non_code init_declarator_list non_code ';' {
      $$ = new Declaration();
    }
  /* Static assertion */
  | static_assert_declaration {
      $$ = new Declaration();
    }
  ;

nontype_declaration_specifiers
  : storage_class_specifier non_code declaration_specifiers
  | storage_class_specifier
  | type_qualifier non_code declaration_specifiers
  | type_qualifier
  | function_specifier non_code declaration_specifiers
  | function_specifier
  | alignment_specifier non_code declaration_specifiers
  | alignment_specifier
  ;

declaration_specifiers
  : nontype_declaration_specifiers
  | nontype_declaration_specifiers non_code type_specifier non_code nontype_declaration_specifiers
  | type_specifier non_code nontype_declaration_specifiers
  | nontype_declaration_specifiers non_code type_specifier
  | type_specifier
  ;

init_declarator_list
  : init_declarator
  | init_declarator_list non_code ',' non_code init_declarator {
    error_list.emplace_back(Rule::R_12_A, "Place each variable initialization on its own line");
    delete $2;
    delete $4;
  }
  ;

init_declarator
  : declarator non_code '=' non_code initializer {
    std::vector<Error> errors;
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
    std::vector<Error> errors;
    if (in_function) {
      errors = check_local_variable($1);
    } else {
      errors = check_global_variable($1);
    }
    error_list.insert(error_list.end(), errors.begin(), errors.end());
    error_list.emplace_back(Rule::R_12_B, "\"" + $1->name +
      "\": was not initialized");
  }
  ;

storage_class_specifier
  : TYPEDEF/* identifiers must be flagged as TYPEDEF_NAME */
  | EXTERN
  | STATIC
  | THREAD_LOCAL
  | AUTO
  | REGISTER
  ;

type_specifier
  : VOID
  | CHAR
  | SHORT
  | INT
  | LONG
  | FLOAT
  | DOUBLE
  | SIGNED
  | UNSIGNED
  | BOOL
  | COMPLEX
  | IMAGINARY	  	/* non-mandated extension */
  | atomic_type_specifier
  | struct_or_union_specifier
  | enum_specifier
  | TYPEDEF_NAME		/* after it has been defined as such */
  | IDENTIFIER /* Allow arbitrary ids to be used as types */
  ;

struct_or_union_specifier
  : struct_or_union non_code '{' non_code struct_declaration_list non_code '}'
  | struct_or_union non_code IDENTIFIER non_code '{' non_code struct_declaration_list non_code '}'
  | struct_or_union non_code IDENTIFIER
  ;

struct_or_union
  : STRUCT
  | UNION
  ;

struct_declaration_list
  : struct_declaration
  | struct_declaration_list non_code struct_declaration
  ;

struct_declaration
  : specifier_qualifier_list non_code ';'	/* for anonymous struct/union */
  | specifier_qualifier_list non_code struct_declarator_list non_code ';'
  | static_assert_declaration
  ;

type_qualifier_list
  : type_qualifier non_code specifier_qualifier_list
  | type_qualifier
  ;

specifier_qualifier_list
  : type_specifier
  | type_qualifier_list
  | type_qualifier_list non_code type_specifier
  | type_specifier non_code type_qualifier_list
  | type_qualifier_list non_code type_specifier non_code type_qualifier_list {
  /*
  : type_specifier non_code specifier_qualifier_list {
    }
  | type_specifier
  | type_qualifier non_code specifier_qualifier_list
  | type_qualifier
  ;
  */
    }
  ;

struct_declarator_list
  : struct_declarator
  | struct_declarator_list non_code ',' non_code struct_declarator
  ;

struct_declarator
  : ':' non_code constant_expression
  | declarator non_code ':' non_code constant_expression
  | declarator
  ;

enum_specifier
  : ENUM non_code '{' non_code enumerator_list non_code '}'
  | ENUM non_code '{' non_code enumerator_list non_code ',' non_code '}'
  | ENUM non_code IDENTIFIER '{' non_code enumerator_list non_code '}'
  | ENUM non_code IDENTIFIER '{' non_code enumerator_list non_code ',' non_code '}'
  | ENUM non_code IDENTIFIER
  ;

enumerator_list
  : enumerator
  | enumerator_list non_code ',' non_code enumerator
  ;

enumerator	/* identifiers must be flagged as ENUMERATION_CONSTANT */
  : enumeration_constant non_code '=' non_code constant_expression
  | enumeration_constant
  ;

atomic_type_specifier
  : ATOMIC non_code '(' non_code type_name non_code ')'
  ;

type_qualifier
  : CONST
  | RESTRICT
  | VOLATILE
  | ATOMIC
  ;

function_specifier
  : INLINE
  | NORETURN
  ;

alignment_specifier
  : ALIGNAS non_code '(' non_code type_name non_code ')'
  | ALIGNAS non_code '(' non_code constant_expression non_code ')'
  ;

declarator
  : pointer non_code direct_declarator
  | direct_declarator
  ;

direct_declarator
  : IDENTIFIER {
    $$ = new Declarator($1);
  }
  | '(' non_code declarator non_code ')'
  | direct_declarator non_code '[' non_code ']'
  | direct_declarator non_code '[' non_code '*' non_code ']'
  | direct_declarator non_code '[' non_code STATIC non_code type_qualifier_list non_code assignment_expression non_code ']'
  | direct_declarator non_code '[' non_code STATIC non_code assignment_expression non_code ']'
  | direct_declarator non_code '[' non_code type_qualifier_list non_code '*' non_code ']'
  | direct_declarator non_code '[' non_code type_qualifier_list non_code STATIC non_code assignment_expression non_code ']'
  | direct_declarator non_code '[' non_code type_qualifier_list non_code assignment_expression non_code ']'
  | direct_declarator non_code '[' non_code type_qualifier_list non_code ']'
  | direct_declarator non_code '[' non_code assignment_expression non_code ']'
  | direct_declarator non_code '(' non_code parameter_type_list non_code ')'
  | direct_declarator non_code '(' non_code ')'
  | direct_declarator non_code '(' non_code identifier_list non_code ')'
  ;

pointer
  : '*' non_code type_qualifier_list pointer
  | '*' non_code type_qualifier_list
  | '*' non_code pointer
  | '*'
  ;

type_qualifier_list
  : type_qualifier
  | type_qualifier_list non_code type_qualifier
  ;


parameter_type_list
  : parameter_list non_code ',' non_code ELLIPSIS
  | parameter_list
  ;

parameter_list
  : parameter_declaration
  | parameter_list non_code ',' non_code parameter_declaration
  ;

parameter_declaration
  : declaration_specifiers non_code declarator
  | declaration_specifiers non_code abstract_declarator
  | declaration_specifiers
  ;

identifier_list
  : IDENTIFIER
  | identifier_list non_code ',' non_code IDENTIFIER
  ;

type_name
  : specifier_qualifier_list non_code abstract_declarator
  | specifier_qualifier_list
  ;

abstract_declarator
  : pointer direct_abstract_declarator
  | pointer
  | direct_abstract_declarator
  ;

direct_abstract_declarator
  : '(' non_code abstract_declarator non_code ')'
  | '[' non_code ']'
  | '[' non_code '*' non_code ']'
  | '[' non_code STATIC non_code type_qualifier_list non_code assignment_expression non_code ']'
  | '[' non_code STATIC non_code assignment_expression non_code ']'
  | '[' non_code type_qualifier_list non_code STATIC assignment_expression non_code ']'
  | '[' non_code type_qualifier_list non_code assignment_expression ']'
  | '[' non_code type_qualifier_list non_code ']'
  | '[' non_code assignment_expression non_code ']'
  | direct_abstract_declarator non_code '[' non_code ']'
  | direct_abstract_declarator non_code '[' non_code '*' non_code ']'
  | direct_abstract_declarator non_code '[' non_code STATIC non_code type_qualifier_list non_code assignment_expression non_code ']'
  | direct_abstract_declarator non_code '[' non_code STATIC non_code assignment_expression non_code ']'
  | direct_abstract_declarator non_code '[' non_code type_qualifier_list non_code assignment_expression non_code ']'
  | direct_abstract_declarator non_code '[' non_code type_qualifier_list non_code STATIC non_code assignment_expression non_code ']'
  | direct_abstract_declarator non_code '[' non_code type_qualifier_list non_code ']'
  | direct_abstract_declarator non_code '[' non_code assignment_expression non_code ']'
  | '(' non_code ')'
  | '(' non_code parameter_type_list non_code ')'
  | direct_abstract_declarator non_code '(' non_code ')'
  | direct_abstract_declarator non_code '(' non_code parameter_type_list non_code ')'
  ;

initializer
  : '{' non_code initializer_list non_code '}'
  | '{' non_code initializer_list non_code ',' non_code '}'
  | assignment_expression
  ;

initializer_list
  : designation non_code initializer
  | initializer
  | initializer_list non_code ',' non_code designation non_code initializer
  | initializer_list non_code ',' non_code initializer
  ;

designation
  : designator_list non_code '='
  ;

designator_list
  : designator
  | designator_list non_code designator
  ;

designator
  : '[' non_code constant_expression non_code ']'
  | '.' non_code IDENTIFIER
  ;

static_assert_declaration
  : STATIC_ASSERT non_code '(' non_code constant_expression non_code ',' non_code STRING_LITERAL non_code ')' non_code ';'
  ;

statement
  : labeled_statement
  | compound_statement
  | expression_statement
  | selection_statement
  | iteration_statement
  | jump_statement
  ;

labeled_statement
  : IDENTIFIER non_code ':' non_code statement
  | CASE constant_expression non_code ':' non_code statement
  | DEFAULT non_code ':' non_code statement
  ;

compound_statement
  : '{' non_code '}'
  | '{' non_code block_item_list non_code '}'
  ;

block_item_list
  : block_item
  | block_item_list non_code block_item
  ;

block_item
  : declaration
  | statement
  ;

expression_statement
  : non_code ';'
  | expression non_code ';'
  ;

selection_statement
  : IF non_code '(' expression ')' non_code statement non_code ELSE non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
    delete $8;
    delete $10;
  }
  | IF non_code '(' expression ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
  }
  | SWITCH non_code '(' non_code expression non_code ')' non_code statement
  ;

iteration_statement
  : WHILE non_code '(' non_code expression non_code ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
  }
  | DO non_code statement non_code WHILE non_code '(' non_code expression non_code ')' non_code ';' {
    // TODO check control flow spacing here
  }
  | FOR non_code '(' non_code expression_statement non_code expression_statement non_code ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code expression_statement non_code expression_statement non_code expression non_code ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code declaration non_code expression_statement non_code ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR non_code '(' non_code declaration non_code expression_statement non_code expression non_code ')' non_code statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  ;

jump_statement
  : GOTO non_code IDENTIFIER non_code ';'
  | CONTINUE non_code ';'
  | BREAK non_code ';'
  | RETURN non_code ';'
  | RETURN non_code expression non_code ';'
  ;

translation_unit
  : {
      // Create a new translation unit
      $$ = new TranslationUnit();
    }
  | translation_unit non_code external_declaration {
      // Add the new declaration to the current translation unit
      // TODO add the non_code as well
      $$ = $1->add_declaration(NULL);
    }
  ;

external_declaration
  : function_definition {
      statement_list.emplace_back(StatementType::OTHER);

      $$ = new ExternalDeclaration($1);
    }
  | declaration {
      statement_list.emplace_back(StatementType::OTHER);

      $$ = new ExternalDeclaration($1);
    }
  | DEFINE_ID DEFINE_BODY {
      define_list.emplace_back(DefineType::DEFINE, std::string($1), @1.first_line-1);
      check_constant_name(std::string($1), @1.first_line-1);
      char * body = $2;
      body[strlen(body)-1] = '\0';
      check_constant_body(body, @1.first_line-1);

      $$ = new ExternalDeclaration(new PoundDefine());
    }
  | INCLUDE non_code STRING_LITERAL {
      std::size_t len = strlen($3);
      while ($3[len-1] == '\n') {
        $3[len-1] = '\0';
        len--;
      }
      include_list.emplace_back(true, $3, @1.first_line-1);
      free($2);

      $$ = new ExternalDeclaration(new PoundInclude());
    }
  | INCLUDE non_code GLOBAL_INCLUDE {
      include_list.emplace_back(false, $3, @1.first_line-1);
      free($2);

      $$ = new ExternalDeclaration(new PoundInclude());
    }
  | IFNDEF non_code IDENTIFIER {
      define_list.emplace_back(DefineType::IFNDEF, $3, @1.first_line-1);
      free($2);

      $$ = new ExternalDeclaration(new PoundIfNDef());
    }
  | IFNDEF non_code I_CONSTANT {
      free($2);

      $$ = new ExternalDeclaration(new PoundIfNDef());
    }
  | IFDEF non_code IDENTIFIER {
      define_list.emplace_back(DefineType::IFDEF, $3, @1.first_line-1);
      free($2);

      $$ = new ExternalDeclaration(new PoundIfDef());
    }
  | IFDEF non_code I_CONSTANT {
      free($2);

      $$ = new ExternalDeclaration(new PoundIfDef());
    }
  | ENDIF {
      define_list.emplace_back(DefineType::ENDIF, "", @1.first_line-1);

      $$ = new ExternalDeclaration(new PoundEndIf());
    }
  ;

function_definition
  : declaration_specifiers non_code declarator non_code declaration_list {
      //printf("start function\n");
      in_function = true;
    } non_code compound_statement {
      //printf("end function\n");
      in_function = false;

      $$ = new FunctionDefinition();
    }
  | declaration_specifiers non_code declarator {
      //printf("start function\n");
      in_function = true;
    } non_code compound_statement {
      //printf("end function\n");
      in_function = false;
      delete $2;
      delete $5;

      $$ = new FunctionDefinition();
    }
  ;

declaration_list
  : declaration
  | declaration_list non_code declaration
  ;

non_code
  : non_code SPACE {$1->add(true); $$ = $1;}
  | non_code TAB {$1->add(false); $$ = $1;}
  | non_code SL_COMMENT { /* TODO use comments */ $$ = $1;}
  | non_code ML_COMMENT { /* TODO use comments */ $$ = $1;}
  | {$$ = new Indent();}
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
}

/*
void yyerror(const char *s)
{
  fflush(stdout);
  fprintf(stderr, "*** %s\n", s);
}
*/
