# =================================
#       Wicked Language Makefile
# =================================

CC = gcc
LEX = flex
YACC = bison

TARGET = wicked

SOURCE = main.c \
         parser.tab.c \
         lex.yy.c \
         symbol_table.c

HEADERS = symbol_table.h \
          parser.tab.h

all: $(TARGET)

# Generate Parser
parser.tab.c parser.tab.h: parser.y
	$(YACC) -d parser.y

# Generate Lexer
lex.yy.c: lexer.l parser.tab.h
	$(LEX) lexer.l

# Compile (Added symbol_table.h & symbol_table.c to dependencies)
$(TARGET): parser.tab.c lex.yy.c symbol_table.c $(HEADERS)
	$(CC) $(SOURCE) -o $(TARGET)

# Clean generated files
clean:
	rm -f $(TARGET) $(TARGET).exe
	rm -f parser.tab.c parser.tab.h
	rm -f lex.yy.c

# Run example
run: $(TARGET)
	./$(TARGET) input.txt

.PHONY: all clean run