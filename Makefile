#
# CS252 - Shell Project
#
#Use GNU compiler
cc= clang
CC= clang++
ccFLAGS= -ggdb3 -std=c11
CCFLAGS= -ggdb3 -std=c++17
LDFLAGS= -lfl -lreadline -lncursesw
WARNFLAGS= -Wall -Wextra -pedantic

LEX=flex -l
YACC=yacc -y -d -t --debug

EDIT_MODE_ON=true
DEBUG=

ifdef EDIT_MODE_ON
	EDIT_MODE_OBJECTS=tty-raw-mode.o read-line.o
endif

ifdef DEBUG
	CCFLAGS+= -DDEBUG -DDEBUG_COLOR -fsanitize=address -fsanitize=undefined
endif

all: linter

lex.yy.o: c_grammar.l 
	$(LEX) -o lex.yy.cc c_grammar.l
	$(CC) $(CCFLAGS) -c lex.yy.cc

y.tab.o: c_grammar.y
	$(YACC) -o y.tab.cc c_grammar.y
	$(CC) $(CCFLAGS) -c y.tab.cc

linter.o: linter.cc
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c linter.cc

error.o: error.cc error.hpp
	$(CC) $(CCFLAGS) $(WARNFLAGS) -c error.cc

linter: y.tab.o lex.yy.o linter.o error.o
	$(CC) $(CCFLAGS) $(WARNFLAGS) -o linter linter.o lex.yy.o y.tab.o error.o $(LDFLAGS)

.PHONY: clean
clean:
	rm -f lex.yy.cc y.tab.cc y.tab.hh linter *.o

