#ifndef LINTER_HPP
#define LINTER_HPP

#include <vector>
#include <string>

#include "error.hpp"
#include "nodes.hpp"

std::vector<Error> check_local_variable(Declarator * decl);
std::vector<Error> check_global_variable(Declarator * decl);

extern std::vector<Error> error_list;

#endif  // LINTER_HPP
