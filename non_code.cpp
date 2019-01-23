#include "non_code.hpp"

#include <string>
#include <vector>

void NonCode::add(bool is_space) {
  if (is_space) {
    contains_spaces = true;
  } else {
    contains_tabs = true;
  }
  level++;
}

void NonCode::add(Type nc_type, std::uint64_t line,
  std::string comment) {
  if (start_line == -1) {
    start_line = line;
  } else {
    end_line = line;
  }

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

bool NonCode::single_space(void) {
  return 1 == level && !contains_tabs &&
    !contains_newlines && !contains_comments;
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
