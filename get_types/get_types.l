%e  1019
%p  2807
%n  371
%k  284
%a  1213
%o  1117

L   [a-zA-Z_]
A   [a-zA-Z_0-9]

%option noyywrap
%option prefix="get_type"

%{
#include <stdio.h>
#ifndef GET_TYPES_TAB_H
#define GET_TYPES_TAB_H
#include "get_types.tab.hh"
#endif

extern GET_TYPESTYPE get_typelval;

%}

%%
"}"                  { return '}'; }
"{"                  { return '{'; }
";"                  { return ';'; }
"typedef"            { return TYPEDEF; }
{L}{A}*              { get_typelval.chars = strdup(yytext); return IDENTIFIER; }
[ \t\n]              { /* discard whitespace */ }
.                    { /* discard bad characters */ }

%%
