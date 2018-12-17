#ifndef ERROR_HPP
#define ERROR_HPP

#include <string>
#include <iostream>
#include <map>

enum class Rule {
  R_1_A,
  R_1_D,
  R_12_B,
};

extern std::map<Rule, std::string> rule_codes;
extern std::map<Rule, std::string> rules;

class Error {
 public:
  Rule rule;
  std::string code;
  std::string msg;
  std::uint64_t line;
  std::uint64_t col;

  inline Error(Rule rule, std::string msg) : rule(rule), msg(msg) {};

  void print(void) const {
    std::cout << "[" << rule_codes.at(rule) << "] " << msg << "\n";
  }
};

#endif  // ERROR_HPP
