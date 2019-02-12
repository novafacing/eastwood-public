cc= clang
CC= clang++
ccFLAGS= -std=c11
CCFLAGS= -std=c++17 -I ./third_party/tclap-1.2.2/include
LDFLAGS= -lstdc++fs
WARNFLAGS= -Wall -Wextra -pedantic

LEX=flex
YACC=bison

LEXFLAGS=
YACCFLAGS= -d

DEBUG=1
RELEASE=

AST_NODE_OBJS=expressions.o statements.o declarators.o non_code.o nodes.o

ifdef DEBUG
	ccFLAGS+= -ggdb3 -DDEBUG
	CCFLAGS+= -ggdb3 -DDEBUG
	YACCFLAGS+= --debug --verbose
endif

ifdef RELEASE
	ccFLAGS+= -O3
	CCFLAGS+= -O3
endif

all: linter

./get_types/lex.yy.cc: ./get_types/get_types.l
	$(LEX) $(LEXFLAGS) -o ./get_types/lex.yy.cc ./get_types/get_types.l

./get_types/get_types.tab.hh: ./get_types/get_types.y
	$(YACC) $(YACCFLAGS) -o ./get_types/get_types.tab.cc ./get_types/get_types.y

./get_types/lex.yy.o: ./get_types/lex.yy.cc ./get_types/get_types.tab.cc ./get_types/get_types.tab.hh
	$(CC) $(CCFLAGS) -o ./get_types/lex.yy.o -c ./get_types/lex.yy.cc

./get_types/get_types.tab.cc: ./get_types/get_types.y
	$(YACC) -o ./get_types/get_types.tab.cc ./get_types/get_types.y

./get_types/get_types.tab.o: ./get_types/get_types.tab.cc
	$(CC) $(CCFLAGS) -o ./get_types/get_types.tab.o -c ./get_types/get_types.tab.cc

lex.yy.cc: c_grammar.l
	$(LEX) $(LEXFLAGS) -o lex.yy.cc c_grammar.l

lex.yy.o: lex.yy.cc
	$(CC) $(CCFLAGS) -c lex.yy.cc

y.tab.cc: c_grammar.y
	$(YACC) $(YACCFLAGS) -o y.tab.cc c_grammar.y

y.tab.o: y.tab.cc
	$(CC) $(CCFLAGS) -c y.tab.cc

linter.o: linter.cc linter.hpp nodes.hpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c linter.cc

printer.o: printer.cpp nodes.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c printer.cpp


check_indents.o: check_indents.cpp nodes.hpp linter.hpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c check_indents.cpp

check_function_returns.o: check_function_returns.cpp nodes.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c check_function_returns.cpp

error.o: error.cpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c error.cpp

expressions.o: expressions.cpp expressions.hpp declarators.hpp declarators.cpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c expressions.cpp

statements.o: statements.cpp statements.hpp non_code.hpp non_code.cpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c statements.cpp

declarators.o: declarators.cpp declarators.hpp expressions.hpp expressions.cpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c declarators.cpp

non_code.o: non_code.cpp non_code.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c non_code.cpp

nodes.o: nodes.cpp nodes.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c nodes.cpp

linter: y.tab.o lex.yy.o linter.o error.o printer.o ./get_types/lex.yy.o ./get_types/get_types.tab.o check_function_returns.o check_indents.o $(AST_NODE_OBJS)
	$(CC) $(CCFLAGS) $(WARNFLAGS) -o linter linter.o printer.o check_function_returns.o lex.yy.o y.tab.o ./get_types/lex.yy.o ./get_types/get_types.tab.o error.o check_indents.o $(AST_NODE_OBJS) $(LDFLAGS)

.PHONY: test
test:
	$(MAKE) -C ./gtest_suite still_passing

.PHONY: lint
lint:
	cpplint *.cpp *.hpp linter.cc

.PHONY: clean
clean:
	rm -f lex.yy.cc y.tab.cc y.tab.hh linter *.o
