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

#include "error.hpp"

/* C++ System Headers */
#include <map>
#include <string>

std::map<Rule, std::string> rule_codes {
  {Rule::R_1_A, "I.A"},
  {Rule::R_1_B, "I.B"},
  {Rule::R_1_C, "I.C"},
  {Rule::R_1_D, "I.D"},
  {Rule::R_2_A, "II.A"},
  {Rule::R_2_B, "II.B"},
  {Rule::R_3_A, "III.A"},
  {Rule::R_3_B, "III.B"},
  {Rule::R_3_C, "III.C"},
  {Rule::R_3_D, "III.D"},
  {Rule::R_3_E, "III.E"},
  {Rule::R_3_F, "III.F"},
  {Rule::R_4_A, "IV.A"},
  {Rule::R_4_B, "IV.B"},
  {Rule::R_4_C, "IV.C"},
  {Rule::R_5_A, "V.A"},
  {Rule::R_5_B, "V.B"},
  {Rule::R_5_C, "V.C"},
  {Rule::R_5_D, "V.D"},
  {Rule::R_5_E, "V.E"},
  {Rule::R_6, "VI"},
  {Rule::R_7, "VII"},
  {Rule::R_8_A, "VIII.A"},
  {Rule::R_8_B, "VIII.B"},
  {Rule::R_8_C, "VIII.C"},
  {Rule::R_8_D, "VIII.D"},
  {Rule::R_8_E, "VIII.E"},
  {Rule::R_8_F, "VIII.F"},
  {Rule::R_8_G, "VIII.G"},
  {Rule::R_9_A, "IX.A"},
  {Rule::R_9_B, "IX.B"},
  {Rule::R_9_C, "IX.C"},
  {Rule::R_9_D, "IX.D"},
  {Rule::R_9_E, "IX.E"},
  {Rule::R_10, "X"},
  {Rule::R_11_A, "XI.A"},
  {Rule::R_11_B, "XI.B"},
  {Rule::R_11_C, "XI.C"},
  {Rule::R_11_D, "XI.D"},
  {Rule::R_11_E, "XI.E"},
  {Rule::R_12_A, "XII.A"},
  {Rule::R_12_B, "XII.B"},
  {Rule::R_12_C, "XII.C"},
};

std::map<Rule, std::string> rules {
  {Rule::R_1_A, "Variable names should be in all lowercase."},
  {Rule::R_1_B, "Use descriptive and meaningful variable names."},
  {Rule::R_1_C, "All constants must be all uppercase, and contain at least two "
    "characters.  Constants must be declared using #define.  A constant "
    "numberic value assigned must be inclosed in parenthesis.  String "
    "constants need to be placed in quotes but do not have surrounding "
    "parentesis."},
  {Rule::R_1_D, "All global variables must be started with prefix \"g_\". "
    "Declarations/definitions should be at the top of the file."},
  {Rule::R_2_A, "Line length should not exceed 80 characters."},
  {Rule::R_2_B, "Function length should not be too long."},
  {Rule::R_3_A, "One space must be placed after all structure control, and "
    "flow commands."},
  {Rule::R_3_B, "One space must be placed before and after all logical, and "
    "arithmetic operators; except for unary and data reference operators (i.e. "
    "[], ., &, *, ->)."},
  {Rule::R_3_C, "One space must be placed after all internal commas and "
    "semicolons."},
  {Rule::R_3_D, "#defines need to be grouped together, lined up in column 1, "
    "and have a blank line above and below it"},
  {Rule::R_3_E, "There should not be trailing whitespace on any line."},
  {Rule::R_3_F, "Cannot put space between function name and parentheses "
    "preceding argument list."},
  {Rule::R_4_A, "Two space indentation should be applied to all structure, "
    "control, and flow commands."},
  {Rule::R_4_B, "Function parameters should on the same line unless line "
    "length is exceeded in which case the next line should begin at the same "
    "column position as the parameters on the first line."},
  {Rule::R_4_C, "Do while loops need to be indented with while on the same "
    "line as the closing brace."},
  {Rule::R_5_A, "Comments should be meaningful and not repeat the obvious."},
  {Rule::R_5_B, "Place comments above code rather than besides code."},
  {Rule::R_5_C, "Code and comments must be seperated by blank lines. A blank "
    "line is not required above the comment if it is the first line following "
    "an open brace."},
  {Rule::R_5_D, "Function names must be commented at the end of each "
    "function."},
  {Rule::R_5_E, "Function header comments should have a blank line above and "
    "below."},
  {Rule::R_6, "If multiple logical expressions are used, then the "
    "sub-expressions must be parenthesized."},
  {Rule::R_7, "A header must be placed at the beginning of each function "
    "(including the main program)."},
  {Rule::R_8_A, "In general, every .c file should have an associated .h file."},
  {Rule::R_8_B, "Every header file should compile on its own."},
  {Rule::R_8_C, "All header files should have #define guards to prevent "
    "multiple inclusions. The format of the symbol name should be <FILE>_H."},
  {Rule::R_8_D, "There should be no unix path shortcuts in include "
    "statements."},
  {Rule::R_8_E, "Includes should be ordered per the following example. "
    "Suppose dir/foo.c implements things in dir2/foo.h. Your includes should "
    "be ordered as follows:"},
  {Rule::R_8_F, "All relevant include files must be explicitly included."},
  {Rule::R_8_G, "Non-local includes (standard libraries, etc) must be "
    "surrounded by < and >. Double quotes should only be used for include "
    "files that exist in the local directory structure."},
  {Rule::R_9_A, "Return values of functions such as malloc, calloc, fopen, "
    "fread, fwrite, and system must be checked or returned whenever a "
    "possible error condition exists."},
  {Rule::R_9_B, "When the function fopen is invoked to open a file, fclose "
    "must be used to close the file and the file pointer must be set to null."},
  {Rule::R_9_C, "After dynamically deallocating a pointer using free, the "
    "pointer must be set back to NULL."},
  {Rule::R_9_D, "Appropriate range checking must be used"},
  {Rule::R_9_E, "The appropriately typed symbol should be used to represent 0 "
    "and NULL"},
  {Rule::R_10, "All error messages must be directed to standard error."},
  {Rule::R_11_A, "There should be no tabs in the file."},
  {Rule::R_11_B, "You must use Unix style newline encoding (\\n)"},
  {Rule::R_11_C, "There should be at most one assignment per line."},
  {Rule::R_11_D, "Do not use embedded constants; except for general "
    "initialization purposes"},
  {Rule::R_11_E, "GOTO statements are forbidden."},
  {Rule::R_12_A, "All variables must be initialized at the time they are "
    "declared."},
  {Rule::R_12_B, "All variables must be initialized at the time they are "
    "declared."},
  {Rule::R_12_C, "Variables should be placed in as local a scope as possible, "
    "as close to the first use as possible."},
};

