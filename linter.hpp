#ifndef LINTER_HPP
#define LINTER_HPP

#include <vector>
#include <string>

#include "error.hpp"
#include "nodes.hpp"

std::vector<Error> check_local_variable(Declarator * decl);
std::vector<Error> check_global_variable(Declarator * decl);
std::vector<Error> check_operation_spacing(Indent * indent);
void check_space_arithmetic(Indent * left, Indent * right);
void check_control_flow_spacing(Indent * indent);

extern std::vector<Error> error_list;

#endif  // LINTER_HPP
