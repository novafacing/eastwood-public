%e  1019
%p  2807
%n  371
%k  284
%a  1213
%o  1117

B   [0-1]
O   [0-7]
D   [0-9]
NZ  [1-9]
L   [a-zA-Z_]
A   [a-zA-Z_0-9]
H   [a-fA-F0-9]
HP  (0[xX])
BP  (0[bB])
E   ([Ee][+-]?{D}+)
P   ([Pp][+-]?{D}+)
FS  (f|F|l|L)
IS  (((u|U)(l|L|ll|LL)?)|((l|L|ll|LL)(u|U)?))
CP  (u|U|L)
SP  (u8|u|U|L)
ES  (\\(['"\?\\abfnrtv]|[0-7]{1,3}|x[a-fA-F0-9]+))
WS  [\v\f]

%option bison-bridge
%option yylineno
%option bison-locations
%option noyywrap

%{
#include <stdio.h>
#include "y.tab.hh"
#include "linter.hpp"
#include "non_code.hpp"

extern void yyerror(const char *);  /* prints grammar violation message */
static NonCode * current_non_code = NULL;

static void append_to_non_code(NonCode::Type type, const char * comment = "") {
  if (current_non_code == NULL) {
    current_non_code = new NonCode();
  }
  current_non_code->add(type, comment);
}

#define YY_USER_ACTION yylloc->first_line = yylloc->last_line = yylineno;

%}

%x define define_body ml_comment sl_comment non_code_parser
%%

<INITIAL,non_code_parser>"__attribute__(("{A}+"))" BEGIN(non_code_parser); {
    ; // Do nothing, this is just to discard __attribute__()
    // TODO: Make it so that we just parse everything between the outter ()
  }

<INITIAL,non_code_parser>"#pragma"[^\n]*\n BEGIN(non_code_parser); {
    ; // Do nothing, this is just to discard #pragma
  }

<INITIAL,non_code_parser>"\r" BEGIN(non_code_parser); {
    printf("Found a Carriage Return! Please dos2unix your file\n");
    exit(1);
  }

<INITIAL,non_code_parser>"/*"([^*]|[\n]|(\*+([^*/]|[\n])))*\*+"/" BEGIN(non_code_parser); {
    append_to_non_code(NonCode::Type::ML_COMMENT, yytext+2);
  }

<INITIAL,non_code_parser>"//"[^\n]*\n BEGIN(non_code_parser); {
    append_to_non_code(NonCode::Type::SL_COMMENT, yytext);
    unput('\n');
  }

<INITIAL,non_code_parser>" " BEGIN(non_code_parser); {
    append_to_non_code(NonCode::Type::SPACE);
  }

<INITIAL,non_code_parser>\t BEGIN(non_code_parser); {
    append_to_non_code(NonCode::Type::TAB);
  }

<INITIAL,non_code_parser>(\\)?\n BEGIN(non_code_parser); {
    append_to_non_code(NonCode::Type::NEWLINE);
  }

<non_code_parser>. BEGIN(INITIAL); {
  // Store the non_code and NULL out the global pointer
  yylval->non_code = current_non_code;
  current_non_code = NULL;

  // Replace the character that doesn't match a whitespace or comment.
  //
  // Do so very carefully and the lexer won't even know you took a peek at it
  unput(yytext[0]);

  return NON_CODE;
}

<non_code_parser><<EOF>> BEGIN(INITIAL); {
  // Store the non_code and NULL out the global pointer
  yylval->non_code = current_non_code;
  current_non_code = NULL;
  unput(yytext[0]);

  return NON_CODE;
}

"#"[\t ]*"define"                BEGIN(define);
<define>[ \t]*           { }
<define>{L}{A}*          BEGIN(define_body); { yylval->chars = strdup(yytext); return DEFINE_ID; }

<define_body>([^\n\\](\\\n)?)*\n    BEGIN(INITIAL); {
  char * comm = strstr(yytext, "/*");
  if (comm) {
    // From the end of the string back unput all of the characters until and
    // including the '/*' comment delimiter
    for (const char * end = yytext + strlen(yytext) - 1; end >= comm; end--) {
      unput(*end);
    }

    // Null terminate the start of the comment and return the body of the define
    // up to that point
    *comm = '\0';
    yylval->chars = strdup(yytext);
  } else {

    // Copy the full output out as the define body. And add a newline to the
    // stream for accounting
    yylval->chars = strdup(yytext);
    unput('\n');
  }
  return DEFINE_BODY;
}

"#"[\t ]*"undef"     BEGIN(define);

"#"[\t ]*"else"[^\n]*\n     { /* Drop undefs for now */ }
"#"[\t ]*"include"           { return(INCLUDE); }
"#"[\t ]*"ifndef"            { return(IFNDEF); }
"#"[\t ]*"endif"             { return(ENDIF); }
"#"[\t ]*"ifdef"             { return(IFDEF); }
\<[\/a-zA-Z0-9_.-]+\>        { yylval->chars = strdup(yytext); return (GLOBAL_INCLUDE); }

"auto"               { return(AUTO); }
"break"              { return(BREAK); }
"case"               { return(CASE); }
"char"               { return(CHAR); }
"const"              { return(CONST); }
"continue"           { return(CONTINUE); }
"default"            { return(DEFAULT); }
"do"                 { return(DO); }
"double"             { return(DOUBLE); }
"else"               { return(ELSE); }
"enum"               { return(ENUM); }
"extern"             { return(EXTERN); }
"float"              { return(FLOAT); }
"for"                { return(FOR); }
"goto"               { return(GOTO); }
"if"                 { return(IF); }
"inline"             { return(INLINE); }
"int"                { return(INT); }
"long"               { return(LONG); }
"register"           { return(REGISTER); }
"restrict"           { return(RESTRICT); }
"return"             { return(RETURN); }
"short"              { return(SHORT); }
"signed"             { return(SIGNED); }
"sizeof"             { return(SIZEOF); }
"static"             { return(STATIC); }
"struct"             { return(STRUCT); }
"switch"             { return(SWITCH); }
"typedef"            { return(TYPEDEF); }
"union"              { return(UNION); }
"unsigned"           { return(UNSIGNED); }
"void"               { return(VOID); }
"volatile"           { return(VOLATILE); }
"while"              { return(WHILE); }
"_Alignas"           { return ALIGNAS; }
"_Alignof"           { return ALIGNOF; }
"_Atomic"            { return ATOMIC; }
"_Bool"              { return BOOL; }
"bool"               { return BOOL; }
"_Complex"           { return COMPLEX; }
"_Generic"           { return GENERIC; }
"_Imaginary"         { return IMAGINARY; }
"_Noreturn"          { return NORETURN; }
"_Static_assert"     { return STATIC_ASSERT; }
"_Thread_local"      { return THREAD_LOCAL; }
"__func__"           { return FUNC_NAME; }

{L}{A}*              { yylval->chars = strdup(yytext);
                       if (defined_types.find(yytext) != defined_types.end()) {
                       std::cout << "RETURNING TYPEDEF NAME " << yytext << std::endl;
                        return TYPEDEF_NAME;
                       } else {
                        return IDENTIFIER;
                       }}

{HP}{H}+{IS}?        { yylval->chars = strdup(yytext); return I_CONSTANT; }
{NZ}{D}*{IS}?        { yylval->chars = strdup(yytext); return I_CONSTANT; }
"0"{O}*{IS}?         { yylval->chars = strdup(yytext); return I_CONSTANT; }
{CP}?"'"([^'\\\n]|{ES})+"'" { yylval->chars = strdup(yytext); return I_CONSTANT; }
{BP}{B}*{IS}?        { yylval->chars = strdup(yytext); return I_CONSTANT; }

{D}+{E}{FS}?         { yylval->chars = strdup(yytext); return F_CONSTANT; }
{D}*"."{D}+{E}?{FS}? { yylval->chars = strdup(yytext); return F_CONSTANT; }
{D}+"."{E}?{FS}?     { yylval->chars = strdup(yytext); return F_CONSTANT; }
{HP}{H}+{P}{FS}?     { yylval->chars = strdup(yytext); return F_CONSTANT; }
{HP}{H}*"."{H}+{P}{FS}? { yylval->chars = strdup(yytext); return F_CONSTANT; }
{HP}{H}+"."{P}{FS}?  { yylval->chars = strdup(yytext); return F_CONSTANT; }

({SP}?\"([^"\\\n]|{ES})*\"{WS}*)+ {yylval->chars = strdup(yytext); return STRING_LITERAL; }

"..."                { return ELLIPSIS; }
">>="                { return RIGHT_ASSIGN; }
"<<="                { return LEFT_ASSIGN; }
"+="                 { return ADD_ASSIGN; }
"-="                 { return SUB_ASSIGN; }
"*="                 { return MUL_ASSIGN; }
"/="                 { return DIV_ASSIGN; }
"%="                 { return MOD_ASSIGN; }
"&="                 { return AND_ASSIGN; }
"^="                 { return XOR_ASSIGN; }
"|="                 { return OR_ASSIGN; }
">>"                 { return RIGHT_OP; }
"<<"                 { return LEFT_OP; }
"++"                 { return INC_OP; }
"--"                 { return DEC_OP; }
"->"                 { return PTR_OP; }
"&&"                 { return AND_OP; }
"||"                 { return OR_OP; }
"<="                 { return LE_OP; }
">="                 { return GE_OP; }
"=="                 { return EQ_OP; }
"!="                 { return NE_OP; }
";"                  { return ';'; }
("{"|"<%")           { return '{'; }
("}"|"%>")           { return '}'; }
","                  { return ','; }
":"                  { return ':'; }
"="                  { return '='; }
"("                  { return '('; }
")"                  { return ')'; }
("["|"<:")           { return '['; }
("]"|":>")           { return ']'; }
"."                  { return '.'; }
"&"                  { return '&'; }
"!"                  { return '!'; }
"~"                  { return '~'; }
"-"                  { return '-'; }
"+"                  { return '+'; }
"*"                  { return '*'; }
"/"                  { return '/'; }
"%"                  { return '%'; }
"<"                  { return '<'; }
">"                  { return '>'; }
"^"                  { return '^'; }
"|"                  { return '|'; }
"?"                  { return '?'; }

{WS}+                { /* whitespace separates tokens */ }
.                    { /* discard bad characters */ }

%%
