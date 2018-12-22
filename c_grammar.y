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
}

%token  <chars> IDENTIFIER GLOBAL_INCLUDE STRING_LITERAL DEFINE_ID DEFINE_BODY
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

%type <declarator> direct_declarator
%type <declarator> declarator
%type <indent> indent

%start translation_unit
%%

primary_expression
  : IDENTIFIER
  | constant
  | string
  | '(' indent expression indent ')'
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
  : GENERIC indent '(' indent assignment_expression indent ',' indent generic_assoc_list indent ')'
  ;

generic_assoc_list
  : generic_association
  | generic_assoc_list indent ',' indent generic_association
  ;

generic_association
  : type_name indent ':' indent assignment_expression
  | DEFAULT indent ':' indent assignment_expression
  ;

postfix_expression
  : primary_expression
  | postfix_expression indent '[' indent expression indent ']'
  | postfix_expression indent '(' indent ')'
  | postfix_expression indent '(' indent argument_expression_list indent ')'
  | postfix_expression indent '.' indent IDENTIFIER
  | postfix_expression indent PTR_OP indent IDENTIFIER
  | postfix_expression indent INC_OP
  | postfix_expression indent DEC_OP
  | '(' indent type_name indent ')' indent '{' indent initializer_list indent '}'
  | '(' indent type_name indent ')' indent '{' indent initializer_list indent ',' indent '}'
  ;

argument_expression_list
  : assignment_expression
  | argument_expression_list indent ',' indent assignment_expression
  ;

unary_expression
  : postfix_expression
  | INC_OP indent unary_expression
  | DEC_OP indent unary_expression
  | unary_operator indent cast_expression
  | SIZEOF indent unary_expression {
      //| SIZEOF indent '(' indent type_name indent ')'
    }
  | ALIGNOF indent '(' indent type_name indent ')'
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
  | '(' indent type_name indent ')' indent cast_expression
  ;

multiplicative_expression
  : cast_expression
  | multiplicative_expression indent '*' indent cast_expression {
    check_space_arithmetic($2, $4);
  }
  | multiplicative_expression indent '/' indent cast_expression {
    check_space_arithmetic($2, $4);
  }
  | multiplicative_expression indent '%' indent cast_expression {
    check_space_arithmetic($2, $4);
  }
  ;

additive_expression
  : multiplicative_expression
  | additive_expression indent '+' indent multiplicative_expression {
    check_space_arithmetic($2, $4);
  }
  | additive_expression indent '-' indent multiplicative_expression {
    check_space_arithmetic($2, $4);
  }
  ;

shift_expression
  : additive_expression
  | shift_expression indent LEFT_OP indent additive_expression {
    check_space_arithmetic($2, $4);
  }
  | shift_expression indent RIGHT_OP indent additive_expression {
    check_space_arithmetic($2, $4);
  }
  ;

relational_expression
  : shift_expression
  | relational_expression indent '<' indent shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression indent '>' indent shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression indent LE_OP indent shift_expression {
    check_space_arithmetic($2, $4);
  }
  | relational_expression indent GE_OP indent shift_expression {
    check_space_arithmetic($2, $4);
  }
  ;

equality_expression
  : relational_expression
  | equality_expression indent EQ_OP indent relational_expression {
    check_space_arithmetic($2, $4);
  }
  | equality_expression indent NE_OP indent relational_expression {
    check_space_arithmetic($2, $4);
  }
  ;

and_expression
  : equality_expression
  | and_expression indent '&' indent equality_expression {
    check_space_arithmetic($2, $4);
  }
  ;

exclusive_or_expression
  : and_expression
  | exclusive_or_expression indent '^' indent and_expression {
    check_space_arithmetic($2, $4);
  }
  ;

inclusive_or_expression
  : exclusive_or_expression
  | inclusive_or_expression indent '|' indent exclusive_or_expression {
    check_space_arithmetic($2, $4);
  }
  ;

logical_and_expression
  : inclusive_or_expression
  | logical_and_expression indent AND_OP indent inclusive_or_expression {
    check_space_arithmetic($2, $4);
  }
  ;

logical_or_expression
  : logical_and_expression
  | logical_or_expression indent OR_OP indent logical_and_expression {
    check_space_arithmetic($2, $4);
  }
  ;

conditional_expression
  : logical_or_expression
  | logical_or_expression indent '?' indent expression indent ':' indent conditional_expression
  ;

assignment_expression
  : conditional_expression
  | unary_expression indent assignment_operator indent assignment_expression {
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
  | expression indent ',' indent assignment_expression
  ;

constant_expression
  : conditional_expression	/* with constraints */
  ;

declaration
  /* Defines just a type */
  : declaration_specifiers indent ';'
  | declaration_specifiers indent init_declarator_list indent ';' {

    }
  /* Static assertion */
  | static_assert_declaration
  ;

nontype_declaration_specifiers
  : storage_class_specifier indent declaration_specifiers
  | storage_class_specifier
  | type_qualifier indent declaration_specifiers
  | type_qualifier
  | function_specifier indent declaration_specifiers
  | function_specifier
  | alignment_specifier indent declaration_specifiers
  | alignment_specifier
  ;

declaration_specifiers
  : nontype_declaration_specifiers
  | nontype_declaration_specifiers indent type_specifier indent nontype_declaration_specifiers
  | type_specifier indent nontype_declaration_specifiers
  | nontype_declaration_specifiers indent type_specifier
  | type_specifier
  ;

init_declarator_list
  : init_declarator
  | init_declarator_list indent ',' indent init_declarator {
    error_list.emplace_back(Rule::R_12_A, "Place each variable initialization on its own line");
    delete $2;
    delete $4;
  }
  ;

init_declarator
  : declarator indent '=' indent initializer {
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
  : struct_or_union indent '{' indent struct_declaration_list indent '}'
  | struct_or_union indent IDENTIFIER indent '{' indent struct_declaration_list indent '}'
  | struct_or_union indent IDENTIFIER
  ;

struct_or_union
  : STRUCT
  | UNION
  ;

struct_declaration_list
  : struct_declaration
  | struct_declaration_list indent struct_declaration
  ;

struct_declaration
  : specifier_qualifier_list indent ';'	/* for anonymous struct/union */
  | specifier_qualifier_list indent struct_declarator_list indent ';'
  | static_assert_declaration
  ;

type_qualifier_list
  : type_qualifier indent specifier_qualifier_list
  | type_qualifier
  ;

specifier_qualifier_list
  : type_specifier
  | type_qualifier_list
  | type_qualifier_list indent type_specifier
  | type_specifier indent type_qualifier_list
  | type_qualifier_list indent type_specifier indent type_qualifier_list {
  /*
  : type_specifier indent specifier_qualifier_list {
    }
  | type_specifier
  | type_qualifier indent specifier_qualifier_list
  | type_qualifier
  ;
  */
    }
  ;

struct_declarator_list
  : struct_declarator
  | struct_declarator_list indent ',' indent struct_declarator
  ;

struct_declarator
  : ':' indent constant_expression
  | declarator indent ':' indent constant_expression
  | declarator
  ;

enum_specifier
  : ENUM indent '{' indent enumerator_list indent '}'
  | ENUM indent '{' indent enumerator_list indent ',' indent '}'
  | ENUM indent IDENTIFIER '{' indent enumerator_list indent '}'
  | ENUM indent IDENTIFIER '{' indent enumerator_list indent ',' indent '}'
  | ENUM indent IDENTIFIER
  ;

enumerator_list
  : enumerator
  | enumerator_list indent ',' indent enumerator
  ;

enumerator	/* identifiers must be flagged as ENUMERATION_CONSTANT */
  : enumeration_constant indent '=' indent constant_expression
  | enumeration_constant
  ;

atomic_type_specifier
  : ATOMIC indent '(' indent type_name indent ')'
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
  : ALIGNAS indent '(' indent type_name indent ')'
  | ALIGNAS indent '(' indent constant_expression indent ')'
  ;

declarator
  : pointer indent direct_declarator
  | direct_declarator
  ;

direct_declarator
  : IDENTIFIER {
    $$ = new Declarator($1);
  }
  | '(' indent declarator indent ')'
  | direct_declarator indent '[' indent ']'
  | direct_declarator indent '[' indent '*' indent ']'
  | direct_declarator indent '[' indent STATIC indent type_qualifier_list indent assignment_expression indent ']'
  | direct_declarator indent '[' indent STATIC indent assignment_expression indent ']'
  | direct_declarator indent '[' indent type_qualifier_list indent '*' indent ']'
  | direct_declarator indent '[' indent type_qualifier_list indent STATIC indent assignment_expression indent ']'
  | direct_declarator indent '[' indent type_qualifier_list indent assignment_expression indent ']'
  | direct_declarator indent '[' indent type_qualifier_list indent ']'
  | direct_declarator indent '[' indent assignment_expression indent ']'
  | direct_declarator indent '(' indent parameter_type_list indent ')'
  | direct_declarator indent '(' indent indent ')'
  | direct_declarator indent '(' indent identifier_list indent ')'
  ;

pointer
  : '*' indent type_qualifier_list pointer
  | '*' indent type_qualifier_list
  | '*' indent pointer
  | '*'
  ;

type_qualifier_list
  : type_qualifier
  | type_qualifier_list indent type_qualifier
  ;


parameter_type_list
  : parameter_list indent ',' indent ELLIPSIS
  | parameter_list
  ;

parameter_list
  : parameter_declaration
  | parameter_list indent ',' indent parameter_declaration
  ;

parameter_declaration
  : declaration_specifiers indent declarator
  | declaration_specifiers indent abstract_declarator
  | declaration_specifiers
  ;

identifier_list
  : IDENTIFIER
  | identifier_list indent ',' indent IDENTIFIER
  ;

type_name
  : specifier_qualifier_list indent abstract_declarator
  | specifier_qualifier_list
  ;

abstract_declarator
  : pointer direct_abstract_declarator
  | pointer
  | direct_abstract_declarator
  ;

direct_abstract_declarator
  : '(' indent abstract_declarator indent ')'
  | '[' indent ']'
  | '[' indent '*' indent ']'
  | '[' indent STATIC indent type_qualifier_list indent assignment_expression indent ']'
  | '[' indent STATIC indent assignment_expression indent ']'
  | '[' indent type_qualifier_list indent STATIC assignment_expression indent ']'
  | '[' indent type_qualifier_list indent assignment_expression ']'
  | '[' indent type_qualifier_list indent ']'
  | '[' indent assignment_expression indent ']'
  | direct_abstract_declarator indent '[' indent ']'
  | direct_abstract_declarator indent '[' indent '*' indent ']'
  | direct_abstract_declarator indent '[' indent STATIC indent type_qualifier_list indent assignment_expression indent ']'
  | direct_abstract_declarator indent '[' indent STATIC indent assignment_expression indent ']'
  | direct_abstract_declarator indent '[' indent type_qualifier_list indent assignment_expression indent ']'
  | direct_abstract_declarator indent '[' indent type_qualifier_list indent STATIC indent assignment_expression indent ']'
  | direct_abstract_declarator indent '[' indent type_qualifier_list indent ']'
  | direct_abstract_declarator indent '[' indent assignment_expression indent ']'
  | '(' indent ')'
  | '(' indent parameter_type_list indent indent ')'
  | direct_abstract_declarator indent '(' indent ')'
  | direct_abstract_declarator indent '(' indent parameter_type_list indent ')'
  ;

initializer
  : '{' indent initializer_list indent '}'
  | '{' indent initializer_list indent ',' indent '}'
  | assignment_expression
  ;

initializer_list
  : designation indent initializer
  | initializer
  | initializer_list indent ',' indent designation indent initializer
  | initializer_list indent ',' indent initializer
  ;

designation
  : designator_list indent '='
  ;

designator_list
  : designator
  | designator_list indent designator
  ;

designator
  : '[' indent constant_expression indent ']'
  | '.' indent IDENTIFIER
  ;

static_assert_declaration
  : STATIC_ASSERT indent '(' indent constant_expression indent ',' indent STRING_LITERAL indent ')' indent ';'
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
  : IDENTIFIER indent ':' indent statement
  | CASE constant_expression indent ':' indent statement
  | DEFAULT indent ':' indent statement
  ;

compound_statement
  : '{' indent '}'
  | '{' indent block_item_list indent '}'
  ;

block_item_list
  : block_item
  | block_item_list indent block_item
  ;

block_item
  : declaration
  | statement
  ;

expression_statement
  : indent ';'
  | expression indent ';'
  ;

selection_statement
  : IF indent '(' expression ')' indent statement indent ELSE indent statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
    delete $8;
    delete $10;
  }
  | IF indent '(' expression ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
  }
  | SWITCH indent '(' indent expression indent ')' indent statement
  ;

iteration_statement
  : WHILE indent '(' indent expression indent ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    delete $6;
  }
  | DO indent statement indent WHILE indent '(' indent expression indent ')' indent ';' {
    // TODO check control flow spacing here
  }
  | FOR indent '(' indent expression_statement indent expression_statement indent ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR indent '(' indent expression_statement indent expression_statement indent expression indent ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR indent '(' indent declaration indent expression_statement indent ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  | FOR indent '(' indent declaration indent expression_statement indent expression indent ')' indent statement {
    check_control_flow_spacing($2);
    delete $2;
    // TODO add more indentation between statements
  }
  ;

jump_statement
  : GOTO indent IDENTIFIER indent ';'
  | CONTINUE indent ';'
  | BREAK indent ';'
  | RETURN indent ';'
  | RETURN indent expression indent ';'
  ;

translation_unit
  :
  | translation_unit external_declaration
  ;

external_declaration
  : function_definition {
      statement_list.emplace_back(StatementType::OTHER);
    }
  | declaration {
      statement_list.emplace_back(StatementType::OTHER);
    }
  | DEFINE_ID DEFINE_BODY {
      define_list.emplace_back(DefineType::DEFINE, std::string($1), @1.first_line-1);
      check_constant_name(std::string($1), @1.first_line-1);
      char * body = $2;
      body[strlen(body)-1] = '\0';
      check_constant_body(body, @1.first_line-1);
    }
  | INCLUDE indent STRING_LITERAL {
      std::size_t len = strlen($3);
      while ($3[len-1] == '\n') {
        $3[len-1] = '\0';
        len--;
      }
      include_list.emplace_back(true, $3, @1.first_line-1);
      free($2);
    }
  | INCLUDE indent GLOBAL_INCLUDE {
      include_list.emplace_back(false, $3, @1.first_line-1);
      free($2);
    }
  | IFNDEF indent IDENTIFIER {
      define_list.emplace_back(DefineType::IFNDEF, $3, @1.first_line-1);
      free($2);
    }
  | IFNDEF indent I_CONSTANT {
      free($2);
    }
  | IFDEF indent IDENTIFIER {
      define_list.emplace_back(DefineType::IFDEF, $3, @1.first_line-1);
      free($2);
    }
  | IFDEF indent I_CONSTANT {
      free($2);
    }
  | ENDIF {
      define_list.emplace_back(DefineType::ENDIF, "", @1.first_line-1);
    }
  | indent
  ;

function_definition
  : declaration_specifiers indent declarator indent declaration_list {
      //printf("start function\n");
      in_function = true;
    } indent compound_statement {
      //printf("end function\n");
      in_function = false;
    }
  | declaration_specifiers indent declarator {
      //printf("start function\n");
      in_function = true;
    } indent compound_statement {
      //printf("end function\n");
      in_function = false;
      delete $2;
      delete $5;
    }
  ;

declaration_list
  : declaration
  | declaration_list indent declaration
  ;

indent
  : indent SPACE {$1->add(true); $$ = $1;}
  | indent TAB {$1->add(false); $$ = $1;}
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
