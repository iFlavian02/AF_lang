/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_BUILD_PARSER_TAB_HPP_INCLUDED
# define YY_YY_BUILD_PARSER_TAB_HPP_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "src/parser.y"

#include <string>
#include <vector>

class Compiler;
class ASTNode;
struct TypeInfo;
struct FieldInit;
struct ParamInfo;

#line 60 "build/parser.tab.hpp"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    RECORD = 258,                  /* "'record'"  */
    VAR = 259,                     /* "'var'"  */
    FUNC = 260,                    /* "'func'"  */
    RUN = 261,                     /* "'run'"  */
    TABLE = 262,                   /* "'table'"  */
    INT_TYPE = 263,                /* "'int'"  */
    FLOAT_TYPE = 264,              /* "'float'"  */
    STRING_TYPE = 265,             /* "'string'"  */
    BOOL_TYPE = 266,               /* "'bool'"  */
    VOID_TYPE = 267,               /* "'void'"  */
    IF = 268,                      /* "'if'"  */
    ELSE = 269,                    /* "'else'"  */
    FOREACH = 270,                 /* "'foreach'"  */
    IN = 271,                      /* "'in'"  */
    RETURN = 272,                  /* "'return'"  */
    PRINT = 273,                   /* "'Print'"  */
    SHOW = 274,                    /* "'Show'"  */
    INSERT = 275,                  /* "'insert'"  */
    INTO = 276,                    /* "'into'"  */
    UPDATE = 277,                  /* "'update'"  */
    SET = 278,                     /* "'set'"  */
    DELETE = 279,                  /* "'delete'"  */
    SELECT = 280,                  /* "'select'"  */
    FROM = 281,                    /* "'from'"  */
    WHERE = 282,                   /* "'where'"  */
    TRUE_LIT = 283,                /* "'true'"  */
    FALSE_LIT = 284,               /* "'false'"  */
    INT_LIT = 285,                 /* "integer literal"  */
    FLOAT_LIT = 286,               /* "float literal"  */
    STRING_LIT = 287,              /* "string literal"  */
    ID = 288,                      /* "identifier"  */
    ASSIGN = 289,                  /* "'='"  */
    ARROW = 290,                   /* "'->'"  */
    EQ = 291,                      /* "'=='"  */
    NEQ = 292,                     /* "'!='"  */
    LE = 293,                      /* "'<='"  */
    GE = 294,                      /* "'>='"  */
    LT = 295,                      /* "'<'"  */
    GT = 296,                      /* "'>'"  */
    AND = 297,                     /* "'&&'"  */
    OR = 298,                      /* "'||'"  */
    NOT = 299,                     /* "'!'"  */
    PLUS = 300,                    /* "'+'"  */
    MINUS = 301,                   /* "'-'"  */
    MUL = 302,                     /* "'*'"  */
    DIV = 303,                     /* "'/'"  */
    MOD = 304,                     /* "'%'"  */
    LBRACE = 305,                  /* "'{'"  */
    RBRACE = 306,                  /* "'}'"  */
    LPAREN = 307,                  /* "'('"  */
    RPAREN = 308,                  /* "')'"  */
    SEMICOLON = 309,               /* "';'"  */
    COLON = 310,                   /* "':'"  */
    COMMA = 311,                   /* "','"  */
    DOT = 312,                     /* "'.'"  */
    UMINUS = 313                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 28 "src/parser.y"

    std::string* strVal;
    TypeInfo* typeVal;
    ASTNode* nodeVal;
    std::vector<ASTNode*>* nodeListVal;
    std::vector<std::string>* strListVal;
    std::vector<FieldInit>* fieldInitListVal;
    FieldInit* fieldInitVal;

#line 145 "build/parser.tab.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (Compiler& compiler);


#endif /* !YY_YY_BUILD_PARSER_TAB_HPP_INCLUDED  */
