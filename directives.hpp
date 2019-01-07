#ifndef DIRECTIVES_HPP
#define DIRECTIVES_HPP

#include <experimental/filesystem>
#include <cstring>

namespace fs = std::experimental::filesystem;

/*
 * Preprocessor Directive Nodes
 */
struct Include {
  bool local;
  fs::path file;
  std::uint64_t line;
  Include(bool local, char * file_name, std::uint64_t line) : local(local), line(line){
    file_name[strlen(file_name)-1] = '\0';
    file_name++;

    file = fs::path(file_name);
  }
  Include(bool local, fs::path file) : local(local), file(file) {}
};

enum class DefineType {
  DEFINE,
  IFNDEF,
  IFDEF,
  UNDEF,
  ENDIF,
};

struct Define {
  DefineType type;
  std::string identifier;
  std::uint64_t line;
  Define(DefineType type,std::string identifier, std::uint64_t line) :
    type(type), identifier(identifier), line(line) {}
};

#endif // DIRECTIVES_HPP
