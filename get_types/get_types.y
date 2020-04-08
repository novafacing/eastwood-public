%code requires
{
  //#define YYPARSE_PARAM scanner
  //#define YYLEX_PARAM scanner

  //extern "C" int yylex();
  //int yylex ( YYSTYPE * lvalp, yyscan_t scanner );
  //extern "C" void yyerror();
  //int yylex (union YYSTYPE * yyval_param, struct YYLTYPE * yylloc_param);
  //extern int yyerror(struct YYLTYPE * yylloc_param, const char *s);

  extern int get_typeerror(const char *s);
  extern int get_typelex();

  #include "get_types.tab.hh"
  //#define YY

  #include <set>
  #include <string>
  #include <iostream>

  #include "../linter.hpp"
}

%glr-parser
%define api.prefix {get_type}

%union
{
  char * chars;
}

%token<chars> IDENTIFIER
%token TYPEDEF

%start goal
%%

goal
  :
  | typedef_statements external_tokens
  ;

external_token
  : '{'
  | '}'
  | ';'
  | IDENTIFIER
  ;

external_tokens
  :
  | external_token external_tokens
  ;

typedef_statements
  : 
  | typedef_statements external_tokens typedef_statement
  ;

typedef_statement
  /* TODO: NEED TO MAKE THIS A REAL TYPEDEF PARSER... */
  : TYPEDEF top_level_type_names IDENTIFIER ';' {
      //printf("typedef: >>>%s<<<\n", $3);
    std::cout << "INSERTING " << $3 << std::endl;
      defined_types.insert($3);
    }
  ;

top_level_type_names
  :
  | top_level_type_names top_level_type_name
  ;

top_level_type_name
  : '{' nested_type_names '}'
  | IDENTIFIER {
    defined_types.insert($1);
  }
  ;

nested_type_names
  :
  | nested_type_names nested_type_name
  ;

nested_type_name
  : '{' nested_type_names '}'
  | IDENTIFIER
  | ';'
  ;


%%
#include <stdio.h>
#include "get_types.tab.hh"

int get_typeerror(const char * msg) {
  printf("Failed to parse typedefs: %s\n", msg);
  exit(1);
}
