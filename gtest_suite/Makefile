CC= clang++
CCFLAGS= -std=c++17
GTESTFLAGS= -isystem ${GTEST_DIR}/include -pthread
LDFLAGS= -lstdc++fs
WARNFLAGS= -Wall -Wextra -pedantic

all: 1A_test 1C_test 1D_test 2A_test 3A_test 3B_test 3C_test 3D_test 3E_test 4A_test 4B_test 4C_test 5D_test 5E_test 6_test 7_test 8A_test 8C_test 8E_test 8G_test 12A_test 12B_test

linter_test.o:
	$(CC) $(CCFLAGS) $(WARNFLAGS) -DTESTING -c ../linter.cc -o linter_test.o

1A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./1A/1A_unittest.cc libgtest.a gtest_main.cc -o ./1A/1A_test $(LDFLAGS)

1C_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./1C/1C_unittest.cc libgtest.a gtest_main.cc -o ./1C/1C_test $(LDFLAGS)

1D_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./1D/1D_unittest.cc libgtest.a gtest_main.cc -o ./1D/1D_test $(LDFLAGS)

2A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./2A/2A_unittest.cc libgtest.a gtest_main.cc -o ./2A/2A_test $(LDFLAGS)

3A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./3A/3A_unittest.cc libgtest.a gtest_main.cc -o ./3A/3A_test $(LDFLAGS)

3B_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./3B/3B_unittest.cc libgtest.a gtest_main.cc -o ./3B/3B_test $(LDFLAGS)

3C_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./3C/3C_unittest.cc libgtest.a gtest_main.cc -o ./3C/3C_test $(LDFLAGS)

3D_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./3D/3D_unittest.cc libgtest.a gtest_main.cc -o ./3D/3D_test $(LDFLAGS)

3E_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./3E/3E_unittest.cc libgtest.a gtest_main.cc -o ./3E/3E_test $(LDFLAGS)

4A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./4A/4A_unittest.cc libgtest.a gtest_main.cc -o ./4A/4A_test $(LDFLAGS)

4B_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./4B/4B_unittest.cc libgtest.a gtest_main.cc -o ./4B/4B_test $(LDFLAGS)

4C_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./4C/4C_unittest.cc libgtest.a gtest_main.cc -o ./4C/4C_test $(LDFLAGS)

5D_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./5D/5D_unittest.cc libgtest.a gtest_main.cc -o ./5D/5D_test $(LDFLAGS)

5E_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./5E/5E_unittest.cc libgtest.a gtest_main.cc -o ./5E/5E_test $(LDFLAGS)

6_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./6/6_unittest.cc libgtest.a gtest_main.cc -o ./6/6_test $(LDFLAGS)

7_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./7/7_unittest.cc libgtest.a gtest_main.cc -o ./7/7_test $(LDFLAGS)



8A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./8A/8A_unittest.cc libgtest.a gtest_main.cc -o ./8A/8A_test $(LDFLAGS)

8C_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./8C/8C_unittest.cc libgtest.a gtest_main.cc -o ./8C/8C_test $(LDFLAGS)

8E_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./8E/8E_unittest.cc libgtest.a gtest_main.cc -o ./8E/8E_test $(LDFLAGS)

8G_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./8G/8G_unittest.cc libgtest.a gtest_main.cc -o ./8G/8G_test $(LDFLAGS)

12A_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./12A/12A_unittest.cc libgtest.a gtest_main.cc -o ./12A/12A_test $(LDFLAGS)

12B_test: linter_test.o
	$(CC) $(CCFLAGS) $(WARNFLAGS)  $(GTESTFLAGS) linter_test.o ../y.tab.o ../lex.yy.o ../error.o ./12B/12B_unittest.cc libgtest.a gtest_main.cc -o ./12B/12B_test $(LDFLAGS)

.PHONY: clean
clean:
	rm -f *.o ./*/*_test 
