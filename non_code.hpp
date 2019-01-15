#ifndef NON_CODE_HPP
#define NON_CODE_HPP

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

  inline void add(bool is_space) {
    if (is_space) {
      contains_spaces = true;
    } else {
      contains_tabs = true;
    }
    level++;
  }

  inline void add(Type nc_type, std::uint64_t line, std::string comment = "") {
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

  inline bool single_space(void) {
    return 1 == level && !contains_tabs &&
      !contains_newlines && !contains_comments;
  }

  inline bool empty_line(void) {
    return !contains_tabs && !contains_spaces && !contains_comments &&
      non_code_list.size() == 2;
  }

  inline bool padded_both(void) {
    return non_code_list.size() == 5 &&
      non_code_list[0] == Type::NEWLINE &&
      non_code_list[1] == Type::NEWLINE &&
      non_code_list[2] == Type::ML_COMMENT &&
      non_code_list[3] == Type::NEWLINE &&
      non_code_list[4] == Type::NEWLINE;
  }

  inline bool padded_below(void) {
    return non_code_list.size() == 3 &&
      non_code_list[0] == Type::ML_COMMENT &&
      non_code_list[1] == Type::NEWLINE &&
      non_code_list[2] == Type::NEWLINE;
  }
};

#endif // NON_CODE_HPP
