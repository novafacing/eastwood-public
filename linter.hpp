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

#ifndef LINTER_HPP_
#define LINTER_HPP_

/* C++ System */
#include <set>
#include <string>
#include <vector>

/* Project */
#include "error.hpp"
#include "nodes.hpp"

/* Function Prototypes */
std::vector<Error> get_errors();
std::vector<std::string> check_for_errors(std::string filepath);
std::vector<Error> check_local_variable(Declarator * decl);
std::vector<Error> check_global_variable(Declarator * decl);
void check_constant_name(std::string id, int lineno);
void check_operation_spacing(NonCode * indent);
void check_space_arithmetic(NonCode * left, NonCode * right,
  std::uint64_t line);
void check_control_flow_spacing(NonCode * indent, std::uint64_t line);
void check_unary_data_ref_spacing(NonCode * nc, std::uint64_t line);
void check_function_spacing(NonCode * nc, std::uint64_t line);
void check_internal_spacing(NonCode * indent, std::uint64_t line);
void check_constant_body(std::string constant, int lineno);
template <class Parent>
void check_sub_expr_parens(Expression * left, Expression * right,
  std::size_t line);
void dump_variable_names();
void check_function_length(int first_lineno, int last_lineno);
void check_function_length();
void check_do_while(NonCode * indent, int lineno);
void check_comment_besides_code(NonCode * indent, int lineno);
bool is_paren_or_primary_or_neg(Expression * expr);

/* Bison entrypoints */
int yyparse(void);
int get_typeparse(void);

/* Bison variables */
extern int yydebug;
extern FILE *yyin;
extern FILE *get_typein;

/* Global Variables */
extern std::vector<Error> error_list;
extern std::vector<Include> include_list;
extern std::vector<Define> define_list;
extern std::vector<Statement> statement_list;
extern std::vector<std::string> variable_list;
extern std::vector<std::string> comment_list;
extern TranslationUnit * tu;
extern std::set<std::string> defined_types;

/* Templated function implementations */
template <class Parent>
void check_sub_expr_parens(Expression * left,
  Expression * right, std::size_t line) {
  if ((!is_paren_or_primary_or_neg(left) &&
       !dynamic_cast<Parent *>(left)) ||
      !is_paren_or_primary_or_neg(right)) {
    error_list.emplace_back(Rule::R_6,
      "Subexpressions must be placed in parens", line);
  }
}

#endif  // LINTER_HPP_
