CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -O2
FLEX = flex
BISON = bison

TARGET = may.exe

SRCS = may.c \
       parser/may_parser.tab.c \
       lexer/lex.yy.c \
       parser/ast.c \
       semantic_analyzer/semantic.c \
       ir/ir.c \
       machine_code/risc_v/riscv.c

all: $(TARGET)

parser/may_parser.tab.c parser/may_parser.tab.h: parser/may_parser.y
	$(BISON) -d -o parser/may_parser.tab.c parser/may_parser.y

lexer/lex.yy.c: lexer/may_lexer.l parser/may_parser.tab.h
	$(FLEX) -o lexer/lex.yy.c lexer/may_lexer.l

$(TARGET): parser/may_parser.tab.c lexer/lex.yy.c $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) parser/may_parser.tab.c parser/may_parser.tab.h lexer/lex.yy.c

.PHONY: all clean
