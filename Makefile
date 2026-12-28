CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc -Ibuild
BISON := bison
BISONFLAGS := -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr
FLEX := flex

TARGET := build/lang
PARSER_CPP := build/parser.tab.cpp
PARSER_HPP := build/parser.tab.hpp
LEXER_CPP := build/lex.yy.cpp
HEADERS := $(wildcard src/*.hpp)
SRCS := src/main.cpp src/ErrorHandler.cpp src/Types.cpp src/Value.cpp src/SymTable.cpp src/AST.cpp src/Compiler.cpp $(PARSER_CPP) $(LEXER_CPP)

.PHONY: all clean test

all: $(TARGET)

$(PARSER_CPP): src/parser.y
	mkdir -p build
	$(BISON) $(BISONFLAGS) -o $(PARSER_CPP) src/parser.y

$(PARSER_HPP): $(PARSER_CPP)

$(LEXER_CPP): src/lexer.l $(PARSER_HPP)
	mkdir -p build
	$(FLEX) -o $(LEXER_CPP) src/lexer.l

$(TARGET): $(SRCS) $(HEADERS) $(PARSER_HPP)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(PARSER_CPP) $(PARSER_HPP) $(LEXER_CPP) $(TARGET) build/*.o

test: $(TARGET)
	bash scripts/test_syntax.sh
