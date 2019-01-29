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

#ifndef NON_CODE_HPP_
#define NON_CODE_HPP_

#include <string>
#include <vector>

/* NonCode represents blocks of "code" that are genreally ignored by the
 * compiler. This includes any whitespace and comments
 */
struct NonCode {
  enum class Type {
    SPACE,
    TAB,
    NEWLINE,
    ML_COMMENT,
    SL_COMMENT,
  } type;

  std::uint64_t level = 0;
  std::vector<Type> non_code_list;
  std::vector<std::string> comments;
  std::int64_t start_line = -1;
  std::int64_t end_line;

  bool contains_tabs = false;
  bool contains_spaces = false;
  bool contains_newlines = false;
  bool contains_comments = false;

  void add(Type nc_type, std::string comment = "");
  void add_lines(std::uint64_t start_line, std::uint64_t end_line);
  bool single_space(void);
  bool line_wrap(void);
  bool empty(void);
  bool empty_line(void);
  bool padded_both(void);
  bool padded_below(void);
};

#endif  // NON_CODE_HPP_
