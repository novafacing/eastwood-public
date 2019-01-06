#include "error.hpp"

std::map<Rule, std::string> rule_codes {
  {Rule::R_1_A, "I.A"},
  {Rule::R_1_C, "I.C"},
  {Rule::R_1_D, "I.D"},
  {Rule::R_3_A, "III.A"},
  {Rule::R_3_B, "III.B"},
  {Rule::R_3_C, "III.C"},
  {Rule::R_3_E, "III.E"},
  {Rule::R_6, "VI"},
  {Rule::R_7, "VII"},
  {Rule::R_8_A, "VIII.A"},
  {Rule::R_8_C, "VIII.C"},
  {Rule::R_8_D, "VIII.D"},
  {Rule::R_8_E, "VIII.E"},
  {Rule::R_8_G, "VIII.G"},
  {Rule::R_11_A, "XI.A"},
  {Rule::R_11_B, "XI.B"},
  {Rule::R_12_A, "XII.A"},
  {Rule::R_12_B, "XII.B"},
};

std::map<Rule, std::string> rules {
  {Rule::R_1_A, "Variable names should be in all lowercase."},
  {Rule::R_1_C, "All constants must be all uppercase, and contain at least two characters.  Constants must be declared using #define.  A constant numberic value assigned must be inclosed in parenthesis.  String constants need to be placed in quotes but do not have surrounding parentesis."},
  {Rule::R_1_D, "All global variables must be started with prefix \"g_\". Declarations/definitions should be at the top of the file."},
  {Rule::R_3_A, "One space must be placed after all structure control, and flow commands."},
  {Rule::R_3_B, "One space must be placed before and after all logical, and arithmetic operators; except for unary and data reference operators (i.e. [], ., &, *, ->)."},
  {Rule::R_3_C, "One space must be placed after all internal commas and semicolons."},
  {Rule::R_3_E, "There should not be trailing whitespace on any line."},
  {Rule::R_7, "If multiple logical expressions are used, sub-expressions must be parenthesized."},
  {Rule::R_7, "A header must be placed at the beginning of each function (including the main program)."},
  {Rule::R_8_A, "In general, every .c file should have an associated .h file."},
  {Rule::R_8_C, "All header files should have #define guards to prevent multiple inclusions. The format of the symbol name should be <FILE>_H."},
  {Rule::R_8_D, "There should be no unix path shortcuts in include statements."},
  {Rule::R_8_E, "Includes should be ordered per the following example. Suppose dir/foo.c implements things in dir2/foo.h. Your includes should be ordered as follows:"},
  {Rule::R_8_G, "Non-local includes (standard libraries, etc) must be surrounded by < and >. Double quotes should only be used for include files that exist in the local directory structure."},
  {Rule::R_11_A, "There should be no tabs in the file."},
  {Rule::R_11_B, "There should be at most one assignment per line."},
  {Rule::R_12_A, "All variables must be initialized at the time they are declared."},
  {Rule::R_12_B, "All variables must be initialized at the time they are declared."},
};

