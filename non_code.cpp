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

#include "non_code.hpp"

#include <string>
#include <vector>

void NonCode::add(Type nc_type, std::string comment) {
  non_code_list.push_back(nc_type);
  switch (nc_type) {
    case Type::SPACE:
      contains_spaces = true;
      level++;
      break;
    case Type::TAB:
      contains_tabs = true;
      break;
    case Type::NEWLINE:
      contains_newlines = true;
      break;
    case Type::ML_COMMENT:
      comment = "/*" + comment;
      [[fallthrough]];
    case Type::SL_COMMENT:
      contains_comments = true;
      comments.push_back(comment);
      break;
  }
}

void NonCode::add_lines(std::uint64_t start_line, std::uint64_t end_line) {
  this->start_line = start_line;
  this->end_line = end_line;
}

bool NonCode::single_space(void) {
  return 1 == level && !contains_tabs &&
    !contains_newlines && !contains_comments;
}

bool NonCode::line_wrap(void) {
  return !contains_comments && !non_code_list.empty() &&
    non_code_list[0] == Type::NEWLINE;
}

bool NonCode::empty(void) {
  return !contains_newlines && !contains_tabs &&
    !contains_spaces && !contains_comments;
}

bool NonCode::empty_line(void) {
  return !contains_tabs && !contains_spaces && !contains_comments &&
    non_code_list.size() == 2;
}

bool NonCode::padded_both(void) {
  return non_code_list.size() == 5 &&
    non_code_list[0] == Type::NEWLINE &&
    non_code_list[1] == Type::NEWLINE &&
    non_code_list[2] == Type::ML_COMMENT &&
    non_code_list[3] == Type::NEWLINE &&
    non_code_list[4] == Type::NEWLINE;
}

bool NonCode::padded_below(void) {
  return non_code_list.size() == 3 &&
    non_code_list[0] == Type::ML_COMMENT &&
    non_code_list[1] == Type::NEWLINE &&
    non_code_list[2] == Type::NEWLINE;
}
