#ifndef ERROR_HPP
#define ERROR_HPP

#include <string>
#include <iostream>
#include <map>
#include <vector>

enum class Rule {
  R_1_A,
  R_1_B,
  R_1_C,
  R_1_D,

  R_2_A,
  R_2_B,

  R_3_A, // Mostly done revisit do...while
  R_3_B, // Mostly done
  R_3_C,
  R_3_D,
  R_3_E,
  R_3_F,

  R_4_A,
  R_4_B,
  R_4_C,

  R_5_A,
  R_5_B,
  R_5_C,
  R_5_D,
  R_5_E,

  R_6,

  R_7,

  R_8_A, // Checks for required header file
  R_8_B, // Test compilation of headers?
  R_8_C,
  R_8_D,
  R_8_E, // Mostly done, just need to check for newlines
  R_8_F,
  R_8_G, // Files checked for existence in the local dir

  R_9_A,
  R_9_B,
  R_9_C,
  R_9_D,
  R_9_E,

  R_10,

  R_11_A,
  R_11_B,
  R_11_C,

  R_12_A,
  R_12_B,
  R_12_C,
};

extern std::map<Rule, std::string> rule_codes;
extern std::map<Rule, std::string> rules;
extern int yylineno;

class Error {
 public:
  Rule rule;
  std::string code;
  std::string msg;
  std::uint64_t line;
  std::uint64_t col;
  enum class SeverityLevel {
    ERROR,
    WARN,
  } severity_level;

  [[deprecated]] inline Error(Rule rule, std::string msg,
                              SeverityLevel severity_level = SeverityLevel::ERROR) :
    rule(rule), msg(msg), line(yylineno-1), severity_level(severity_level) {};

  inline Error(Rule rule, std::string msg, std::uint64_t line,
               SeverityLevel severity_level = SeverityLevel::ERROR) :
    rule(rule), msg(msg), line(line), severity_level(severity_level) {};

  void print(void) const {
    std::cout << "[" << rule_codes.at(rule) << " at line: " << (line + 1) << "] " << msg << "\n";
  }

  void print(const std::vector<std::string>& file_lines) const {
    std::cout << "[" << rule_codes.at(rule) << " at line: " << (line + 1) << "] " << msg << "\n";
    if (line < file_lines.size()) {
      std::cout << file_lines[line] << "\n";
    }
    std::cout << "\n";
  }
};

#endif  // ERROR_HPP
