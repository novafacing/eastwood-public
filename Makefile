CC= clang++
CCFLAGS= -std=c++17 -I ./third_party/tclap-1.2.2/include -I ./gtest_suite/gtest_include
GTESTFLAGS= -isystem gtest_include -pthread
LDFLAGS= -lstdc++fs
WARNFLAGS= -Wall -Wextra -pedantic

LEX=flex
YACC=bison

LEXFLAGS=
YACCFLAGS= -d

DEBUG=1
RELEASE=

AST_NODE_OBJS=expressions.o statements.o declarators.o non_code.o nodes.o

PROJECT_DIR= .
TEST_DIR= ./gtest_suite
TEST_BIN_DIR= $(TEST_DIR)/regression

TEST_DEPS= $(PROJECT_DIR)/y.tab.o \
					 $(PROJECT_DIR)/lex.yy.o \
					 $(PROJECT_DIR)/error.o \
					 $(PROJECT_DIR)/printer.o \
					 $(PROJECT_DIR)/get_types/lex.yy.o \
					 $(PROJECT_DIR)/get_types/get_types.tab.o \
					 $(PROJECT_DIR)/check_function_returns.o \
					 $(PROJECT_DIR)/check_indents.o \
					 $(AST_NODE_OBJS)

ifdef DEBUG
	CCFLAGS+= -ggdb3 -DDEBUG
	YACCFLAGS+= --debug --verbose
endif

ifdef RELEASE
	CCFLAGS+= -O3
endif

all: typedef_processor_pre linter regression

###################################################################
# Typedef Parser
###################################################################
typedef_processor_pre:
	$(LEX) ./get_types/get_types.l
	$(YACC) -o ./get_types/get_types.tab.cc ./get_types/get_types.y
	$(YACC) $(YACCFLAGS) -o ./get_types/get_types.tab.cc ./get_types/get_types.y

./get_types/get_types.l: 
	$(LEX) ./get_types/get_types.l

./get_types/lex.yy.cc: ./get_types/get_types.l
	$(LEX) $(LEXFLAGS) -o ./get_types/lex.yy.cc ./get_types/get_types.l

./get_types/get_types.tab.hh: ./get_types/get_types.y
	$(YACC) $(YACCFLAGS) -o ./get_types/get_types.tab.cc ./get_types/get_types.y

./get_types/lex.yy.o: ./get_types/lex.yy.cc ./get_types/get_types.tab.cc \
	./get_types/get_types.tab.hh
	$(CC) $(CCFLAGS) -o ./get_types/lex.yy.o -c ./get_types/lex.yy.cc

./get_types/get_types.tab.cc: ./get_types/get_types.y
	$(YACC) -o ./get_types/get_types.tab.cc ./get_types/get_types.y

./get_types/get_types.tab.o: ./get_types/get_types.tab.cc
	$(CC) $(CCFLAGS) -o ./get_types/get_types.tab.o -c ./get_types/get_types.tab.cc

###################################################################
# ISO C Parser
###################################################################
lex.yy.cc: c_grammar.l
	$(LEX) $(LEXFLAGS) -o lex.yy.cc c_grammar.l

lex.yy.o: lex.yy.cc
	$(CC) $(CCFLAGS) -c lex.yy.cc

y.tab.cc: c_grammar.y
	$(YACC) $(YACCFLAGS) -o y.tab.cc c_grammar.y

y.tab.o: y.tab.cc
	$(CC) $(CCFLAGS) -c y.tab.cc

###################################################################
# AST Passes
###################################################################
printer.o: printer.cpp nodes.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c printer.cpp

check_indents.o: check_indents.cpp nodes.hpp linter.hpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c check_indents.cpp

check_function_returns.o: check_function_returns.cpp nodes.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c check_function_returns.cpp

###################################################################
# AST Nodes
###################################################################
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

###################################################################
# Linter Core
###################################################################
linter.o: linter.cc linter.hpp nodes.hpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c linter.cc

error.o: error.cpp error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c error.cpp

linter: y.tab.o lex.yy.o linter.o error.o printer.o ./get_types/lex.yy.o \
	./get_types/get_types.tab.o check_function_returns.o check_indents.o \
	$(AST_NODE_OBJS)
	$(CC) $(CCFLAGS) $(WARNFLAGS) -o linter linter.o printer.o \
		check_function_returns.o lex.yy.o y.tab.o ./get_types/lex.yy.o \
		./get_types/get_types.tab.o error.o check_indents.o $(AST_NODE_OBJS) \
		$(LDFLAGS)

###################################################################
# TESTS
###################################################################
$(TEST_DIR)/linter_test.o: linter.cc
	$(CC) $(CCFLAGS) $(WARNFLAGS) -DTESTING -c linter.cc -o $(TEST_DIR)/linter_test.o

./gtest_suite/regression/sanitized_test: \
	$(wildcard $(TEST_DIR)/*/*_unitest.cc) $(TEST_DIR)/linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS) -fsanitize=address -fsanitize-recover=address \
		$(GTESTFLAGS) $(TEST_DIR)/linter_test.o \
		$(TEST_DEPS) $(TEST_BIN_DIR)/regression_unittest.cc \
		$(TEST_DIR)/libgtest.a $(TEST_DIR)/gtest_main.cc \
		-o $(TEST_BIN_DIR)/sanitized_test $(LDFLAGS)

./gtest_suite/regression/regression_test: \
	$(wildcard $(TEST_DIR)/*/*_unitest.cc) $(TEST_DIR)/linter_test.o $(TEST_DEPS)
	$(CC) $(CCFLAGS) $(WARNFLAGS) $(GTESTFLAGS) $(TEST_DIR)/linter_test.o \
		$(TEST_DEPS) $(TEST_BIN_DIR)/regression_unittest.cc \
		$(TEST_DIR)/libgtest.a $(TEST_DIR)/gtest_main.cc \
		-o $(TEST_BIN_DIR)/regression_test $(LDFLAGS)

./gtest_suite/regression/only_passing_test: \
	$(wildcard $(TEST_DIR)/*/*_unitest.cc) $(TEST_DIR)/linter_test.o $(TEST_DEPS)
	$(CC) $(CCFLAGS) $(WARNFLAGS) $(GTESTFLAGS) $(TEST_DIR)/linter_test.o \
		$(TEST_DEPS) -DONLY_PASSING $(TEST_BIN_DIR)/regression_unittest.cc \
		$(TEST_DIR)/libgtest.a $(TEST_DIR)/gtest_main.cc \
		-o $(TEST_BIN_DIR)/only_passing_test $(LDFLAGS)

.PHONY: regression
regression: ./gtest_suite/regression/regression_test \
	./gtest_suite/regression/only_passing_test \
	./gtest_suite/regression/sanitized_test

.PHONY: test
test: regression
	cd gtest_suite/regression && ./only_passing_test

.PHONY: san_test
san_test: regression
	export ASAN_OPTIONS=halt_on_error=0;
	cd gtest_suite/regression && \
		ASAN_OPTIONS=alloc_dealloc_mismatch=0:print_summary=false ./sanitized_test

.PHONY: lint
lint:
	cpplint *.cpp *.hpp linter.cc

.PHONY: clean
clean:
	rm -f lex.yy.cc \
		y.tab.cc \
		y.tab.hh \
		linter *.o
	rm -f get_types/get_types.output \
		get_types/get_types.tab.cc \
		get_types/get_types.tab.hh \
		get_types/get_types.tab.o \
		get_types/lex.yy.cc \
		get_types/lex.yy.o
	rm -f $(TEST_BIN_DIR)/only_passing_test
	rm -f $(TEST_BIN_DIR)/regression_test
	rm -f $(TEST_DIR)/linter_test.o
