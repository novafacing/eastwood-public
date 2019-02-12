CC= clang++
CCFLAGS= -std=c++17 -I ../third_party/tclap-1.2.2/include
GTESTFLAGS= -isystem gtest_include -pthread
LDFLAGS= -lstdc++fs
WARNFLAGS= -Wall -Wextra -pedantic

PROJECT_DIR= ..

AST_NODE_OBJS=$(PROJECT_DIR)/expressions.o $(PROJECT_DIR)/statements.o $(PROJECT_DIR)/declarators.o $(PROJECT_DIR)/non_code.o $(PROJECT_DIR)/nodes.o

DEPS= $(PROJECT_DIR)/y.tab.o $(PROJECT_DIR)/lex.yy.o $(PROJECT_DIR)/error.o $(PROJECT_DIR)/printer.o $(PROJECT_DIR)/get_types/lex.yy.o $(PROJECT_DIR)/get_types/get_types.tab.o $(PROJECT_DIR)/check_function_returns.o $(PROJECT_DIR)/check_indents.o $(AST_NODE_OBJS)

.PHONY: all
all: ./1A/1A_test ./1C/1C_test ./1D/1D_test ./2A/2A_test ./3A/3A_test ./3B/3B_test ./3C/3C_test ./3D/3D_test ./3E/3E_test ./3F/3F_test ./4A/4A_test ./4B/4B_test ./4C/4C_test ./5C/5C_test ./5D/5D_test ./5E/5E_test ./6/6_test ./7/7_test ./8A/8A_test ./8B/8B_test ./8C/8C_test ./8D/8D_test ./8E/8E_test ./8G/8G_test ./9B/9B_test ./9C/9C_test ./11A/11A_test ./11B/11B_test ./12A/12A_test ./12B/12B_test regression

linter_test.o: ../linter.cc
	$(CC) $(CCFLAGS) $(WARNFLAGS) -DTESTING -c ../linter.cc -o linter_test.o

./1A/1A_test: ./1A/1A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./1A/1A_unittest.cc libgtest.a gtest_main.cc -o ./1A/1A_test $(LDFLAGS)

./1C/1C_test: ./1C/1C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./1C/1C_unittest.cc libgtest.a gtest_main.cc -o ./1C/1C_test $(LDFLAGS)

./1D/1D_test: ./1D/1D_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./1D/1D_unittest.cc libgtest.a gtest_main.cc -o ./1D/1D_test $(LDFLAGS)

./2A/2A_test: ./2A/2A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./2A/2A_unittest.cc libgtest.a gtest_main.cc -o ./2A/2A_test $(LDFLAGS)

./3A/3A_test: ./3A/3A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3A/3A_unittest.cc libgtest.a gtest_main.cc -o ./3A/3A_test $(LDFLAGS)

./3B/3B_test: ./3B/3B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3B/3B_unittest.cc libgtest.a gtest_main.cc -o ./3B/3B_test $(LDFLAGS)

./3C/3C_test: ./3C/3C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3C/3C_unittest.cc libgtest.a gtest_main.cc -o ./3C/3C_test $(LDFLAGS)

./3D/3D_test: ./3D/3D_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3D/3D_unittest.cc libgtest.a gtest_main.cc -o ./3D/3D_test $(LDFLAGS)

./3E/3E_test: ./3E/3E_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3E/3E_unittest.cc libgtest.a gtest_main.cc -o ./3E/3E_test $(LDFLAGS)

./3F/3F_test: ./3F/3F_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./3F/3F_unittest.cc libgtest.a gtest_main.cc -o ./3F/3F_test $(LDFLAGS)

./4A/4A_test: ./4A/4A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./4A/4A_unittest.cc libgtest.a gtest_main.cc -o ./4A/4A_test $(LDFLAGS)

./4B/4B_test: ./4B/4B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./4B/4B_unittest.cc libgtest.a gtest_main.cc -o ./4B/4B_test $(LDFLAGS)

./4C/4C_test: ./4C/4C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./4C/4C_unittest.cc libgtest.a gtest_main.cc -o ./4C/4C_test $(LDFLAGS)

./5C/5C_test: ./5C/5C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./5C/5C_unittest.cc libgtest.a gtest_main.cc -o ./5C/5C_test $(LDFLAGS)

./5D/5D_test: ./5D/5D_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./5D/5D_unittest.cc libgtest.a gtest_main.cc -o ./5D/5D_test $(LDFLAGS)

./5E/5E_test: ./5E/5E_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./5E/5E_unittest.cc libgtest.a gtest_main.cc -o ./5E/5E_test $(LDFLAGS)

./6/6_test: ./6/6_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./6/6_unittest.cc libgtest.a gtest_main.cc -o ./6/6_test $(LDFLAGS)

./7/7_test: ./7/7_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./7/7_unittest.cc libgtest.a gtest_main.cc -o ./7/7_test $(LDFLAGS)

./8A/8A_test: ./8A/8A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8A/8A_unittest.cc libgtest.a gtest_main.cc -o ./8A/8A_test $(LDFLAGS)

./8B/8B_test: ./8B/8B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8B/8B_unittest.cc libgtest.a gtest_main.cc -o ./8B/8B_test $(LDFLAGS)

./8C/8C_test: ./8C/8C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8C/8C_unittest.cc libgtest.a gtest_main.cc -o ./8C/8C_test $(LDFLAGS)

./8D/8D_test: ./8D/8D_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8D/8D_unittest.cc libgtest.a gtest_main.cc -o ./8D/8D_test $(LDFLAGS)

./8E/8E_test: ./8E/8E_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8E/8E_unittest.cc libgtest.a gtest_main.cc -o ./8E/8E_test $(LDFLAGS)

./8G/8G_test: ./8G/8G_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./8G/8G_unittest.cc libgtest.a gtest_main.cc -o ./8G/8G_test $(LDFLAGS)

./9B/9B_test: ./9B/9B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./9B/9B_unittest.cc libgtest.a gtest_main.cc -o ./9B/9B_test $(LDFLAGS)

./9C/9C_test: ./9C/9C_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./9C/9C_unittest.cc libgtest.a gtest_main.cc -o ./9C/9C_test $(LDFLAGS)

./11A/11A_test: ./11A/11A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./11A/11A_unittest.cc libgtest.a gtest_main.cc -o ./11A/11A_test $(LDFLAGS)

./11B/11B_test: ./11B/11B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./11B/11B_unittest.cc libgtest.a gtest_main.cc -o ./11B/11B_test $(LDFLAGS)

./12A/12A_test: ./12A/12A_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./12A/12A_unittest.cc libgtest.a gtest_main.cc -o ./12A/12A_test $(LDFLAGS)

./12B/12B_test: ./12B/12B_unittest.cc linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o $(DEPS) ./12B/12B_unittest.cc libgtest.a gtest_main.cc -o ./12B/12B_test $(LDFLAGS)

./regression/regression_test: $(wildcard */*_unitest.cc) linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS) $(GTESTFLAGS) linter_test.o $(DEPS) ./regression/regression_unittest.cc libgtest.a gtest_main.cc -o ./regression/regression_test $(LDFLAGS)

./regression/only_passing_test: $(wildcard */*_unitest.cc) linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS) $(GTESTFLAGS) linter_test.o $(DEPS) -DONLY_PASSING ./regression/regression_unittest.cc libgtest.a gtest_main.cc -o ./regression/only_passing_test $(LDFLAGS)

.PHONY: ./regression/only_passing_test ./regression/regression_test
regression: regression/regression_test regression/only_passing_test

.PHONY:
still_passing: regression
	cd regression && ./only_passing_test

.PHONY: clean
clean:
	rm -f *.o ./*/*_test 
