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

#ifndef DIRECTIVES_HPP
#define DIRECTIVES_HPP

#include <experimental/filesystem>
#include <cstring>

namespace fs = std::experimental::filesystem;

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
