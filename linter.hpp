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
std::vector<Error> check_local_variable(Declarator * decl);
std::vector<Error> check_global_variable(Declarator * decl);
void check_operation_spacing(NonCode * indent);
std::vector<Error> get_errors();
std::vector<std::string> check_for_errors(std::string filepath);
void check_space_arithmetic(NonCode * left, NonCode * right,
  std::uint64_t line);
void check_control_flow_spacing(NonCode * indent, std::uint64_t line);
void check_internal_spacing(NonCode * indent, std::uint64_t line);
void check_constant_name(std::string id, int lineno);
void check_constant_body(std::string constant, int lineno);
void check_sub_expr_parens(Expression * left, Expression * right,
  std::size_t line);
void dump_variable_names();
void check_function_length(int first_lineno, int last_lineno);
void check_function_length();
void check_do_while(NonCode * indent, int lineno);
void check_comment_besides_code(NonCode * indent, int lineno);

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

#endif  // LINTER_HPP_
