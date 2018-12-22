#ifndef NODES_HPP
#define NODES_HPP

#include <string>
#include <iostream>
#include <experimental/filesystem>
#include <cstring>
#include <variant>

namespace fs = std::experimental::filesystem;

extern int yylineno;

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

struct Type {
  bool is_alias;
  Type(bool is_alias = false) : is_alias(is_alias) {}
};

enum class StatementType {
  CONSTANT_DEFINITION,
  VARIABLE_DECLARATION,
  OTHER,
};

struct Statement {
  StatementType type;
  std::string name;
  Statement(StatementType type, std::string name = "") :
    type(type), name(name) {}
};

struct FunctionDefinition {
};

struct Declaration {
};

struct PoundInclude {
};

struct PoundDefine {
};

struct PoundIfDef {
};

struct PoundIfNDef {
};

struct PoundEndIf {
};

struct ExternalDeclaration {
  /*
   * One of a variety of declaration types in a C Program
   * Roughly they are
   * - Preprocessor Directives
   * - Global declarations
   * - Function Definitions
   */
  std::variant<Declaration *, PoundDefine *, PoundInclude *,
    PoundIfDef *, PoundIfNDef *, PoundEndIf *, FunctionDefinition *> decl;
  template<class T>
  ExternalDeclaration(T decl) : decl(decl) { }
};

struct NonCode {
};

struct TranslationUnit {
  /*
   * This is a list of declarations and non_code blocks, which make up the file
   */
  std::vector<std::variant<ExternalDeclaration *>> decls;
  TranslationUnit* add_declaration(ExternalDeclaration * decl) {
    decls.push_back(decl);
    return this;
  }
};

#endif  // NODES_HPP
