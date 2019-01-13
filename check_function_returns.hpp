#ifndef CHECK_FUNCTION_RETURNS_HPP
#define CHECK_FUNCTION_RETURNS_HPP

#include <map>
#include <string>

enum class CheckType {
  COMPARE,
  ASSIGN,
  NONE,
};

extern std::map<std::string, CheckType> functions_to_check;

#endif // CHECK_FUNCTION_RETURNS_HPP
