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

  void add(bool is_space);
  void add(Type nc_type, std::uint64_t line, std::string comment = "");
  bool single_space(void);
  bool empty_line(void);
  bool padded_both(void);
  bool padded_below(void);
};

#endif // NON_CODE_HPP
