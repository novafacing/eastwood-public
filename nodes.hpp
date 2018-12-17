#ifndef NODES_HPP
#define NODES_HPP

#include <string>

class Node {
};

struct Declarator {
  std::string name;
  inline explicit Declarator(std::string name) : name(name) { }
};

struct Indent {
  std::uint64_t level = 0;
  bool contains_tabs = false;
  bool contains_spaces = false;
  inline void add(bool is_space) {
    if (is_space) {
      contains_spaces = true;
    } else {
      contains_tabs = true;
    }
    level++;
  }
  inline bool single_space(void) {
    return 1 == level && !contains_tabs;
  }
};

#endif  // NODES_HPP
