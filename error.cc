#include "error.hpp"

std::map<Rule, std::string> rule_codes {
  {Rule::R_1_A, "I.A"},
  {Rule::R_1_D, "I.D"},
  {Rule::R_12_B, "XII.B"},
};

std::map<Rule, std::string> rules {
  {Rule::R_1_A, "Variable names should be in all lowercase."},
  {Rule::R_1_D, "All global variables must be started with prefix \"g_\"."
    "Declarations/definitions should be at the top of the file."},
  {Rule::R_12_B, "All variables must be initialized at the time they are declared."},
};

