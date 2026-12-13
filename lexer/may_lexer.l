%option noyywrap nodefault noinput nounput

%{
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../parser/ast.h"
#include "../parser/may_parser.tab.h"

extern int frontend_error_count;
extern int lexer_last_bad_char;

static int current_line = 1;
static int current_column = 1;

/* Track exact 1-based line and column for every matched lexeme. */
#define YY_USER_ACTION                                                   \
    do {                                                                 \
        int i;                                                           \
        yylloc.first_line = current_line;                                \
        yylloc.first_column = current_column;                            \
        for (i = 0; i < yyleng; ++i) {                                   \
            yylloc.last_line = current_line;                             \
            yylloc.last_column = current_column;                         \
            if (yytext[i] == '\n') {                                     \
                ++current_line;                                          \
                current_column = 1;                                      \
            } else {                                                     \
                ++current_column;                                        \
            }                                                            \
        }                                                                \
    } while (0);

static SourcePos token_position(void) {
    SourcePos pos = { yylloc.first_line, yylloc.first_column };
    return pos;
}

static char unescape_char(const char *s, int *consumed) {
    if (s[0] != '\\') {
        *consumed = 1;
        return s[0];
    }
    *consumed = 2;
    switch (s[1]) {
        case 'n':  return '\n';
        case 't':  return '\t';
        case 'r':  return '\r';
        case '0':  return '\0';
        case '\\': return '\\';
        case '\'': return '\'';
        case '"':  return '"';
        default:   return s[1];
    }
}

static char *unescape_string(const char *raw, int raw_len) {
    char *out = malloc((size_t)raw_len + 1);
    if (!out) {
        fputs("Fatal error: out of memory in lexer.\n", stderr);
        exit(EXIT_FAILURE);
    }
    int j = 0;
    for (int i = 0; i < raw_len; ) {
        int step = 1;
        out[j++] = unescape_char(raw + i, &step);
        i += step;
    }
    out[j] = '\0';
    return out;
}

#define RETURN_TOKEN(kind) do { lexer_last_bad_char = 0; return (kind); } while (0)
%}

DIGIT       [0-9]
LETTER      [A-Za-z_]
ID          {LETTER}({LETTER}|{DIGIT})*
INT         {DIGIT}+
FLOAT       ({DIGIT}+\.{DIGIT}*|\.{DIGIT}+)
IMAGINARY   ({FLOAT}|{INT})i
CHARACTER   ([^\'\\\n]|\\.)
STRING_CHAR ([^\"\\\n]|\\.)
STRING      \"{STRING_CHAR}*\"
RAW_STRING  `[^`]*`
CHAR        \'{CHARACTER}\'
HSPACE      [ \t\r]+
SINGLE_LINE_COMMENT     "//"[^\n]*
MULTILINE_COMMENT       "/*"([^*]|\*+[^*/])*\*+"/"

%%

    /* ________ Keywords ________ */
"break"       { RETURN_TOKEN(BREAK); }
"case"        { RETURN_TOKEN(CASE); }
"const"       { RETURN_TOKEN(CONST); }
"continue"    { RETURN_TOKEN(CONTINUE); }
"default"     { RETURN_TOKEN(DEFAULT); }
"do"          { RETURN_TOKEN(DO); }
"else"        { RETURN_TOKEN(ELSE); }
"for"         { RETURN_TOKEN(FOR); }
"if"          { RETURN_TOKEN(IF); }
"program"     { RETURN_TOKEN(PROGRAM); }
"return"      { RETURN_TOKEN(RETURN); }
"struct"      { RETURN_TOKEN(STRUCT); }
"switch"      { RETURN_TOKEN(SWITCH); }
"var"         { RETURN_TOKEN(VAR); }
"while"       { RETURN_TOKEN(WHILE); }

    /* ________ Boolean Operators ________ */
"&="          { RETURN_TOKEN(AND_ASSIGN); }
"|="          { RETURN_TOKEN(OR_ASSIGN); }
"^="          { RETURN_TOKEN(XOR_ASSIGN); }
"&&"          { RETURN_TOKEN(AND); }
"||"          { RETURN_TOKEN(OR); }
"^^"          { RETURN_TOKEN(XOR); }
"!"           { RETURN_TOKEN(NOT); }

    /* ________ Bitwise Operators ________ */
"&^="         { RETURN_TOKEN(CLEAR_ASSIGN); }
"&^"          { RETURN_TOKEN(BIT_CLEAR); }
"<<="         { RETURN_TOKEN(SLL_ASSIGN); }
">>="         { RETURN_TOKEN(SRL_ASSIGN); }
">>>="        { RETURN_TOKEN(SRA_ASSIGN); }
">>>"         { RETURN_TOKEN(SRA); }
"<<"          { RETURN_TOKEN(SLL); }
">>"          { RETURN_TOKEN(SRL); }
"&"           { RETURN_TOKEN(BITWISE_AND); }
"|"           { RETURN_TOKEN(BITWISE_OR); }
"^"           { RETURN_TOKEN(BITWISE_XOR); }
"~"           { RETURN_TOKEN(BITWISE_NOT); }

    /* ________ Comparison Operators ________ */
"=="          { RETURN_TOKEN(EQ); }
"!="          { RETURN_TOKEN(NE); }
"<="          { RETURN_TOKEN(LE); }
">="          { RETURN_TOKEN(GE); }
"="           { RETURN_TOKEN(ASSIGN); }
"<"           { RETURN_TOKEN(LT); }
">"           { RETURN_TOKEN(GT); }

    /* ________ Arithmetic Operators ________ */
"++"          { RETURN_TOKEN(INCREMENT); }
"--"          { RETURN_TOKEN(DECREMENT); }
"+="          { RETURN_TOKEN(PLUS_ASSIGN); }
"-="          { RETURN_TOKEN(MINUS_ASSIGN); }
"*="          { RETURN_TOKEN(STAR_ASSIGN); }
"/="          { RETURN_TOKEN(SLASH_ASSIGN); }
"%="          { RETURN_TOKEN(MOD_ASSIGN); }
"+"           { RETURN_TOKEN(PLUS); }
"-"           { RETURN_TOKEN(MINUS); }
"*"           { RETURN_TOKEN(STAR); }
"/"           { RETURN_TOKEN(SLASH); }
"%"           { RETURN_TOKEN(MOD); }

    /* ________ Parentheses and Punctuation ________ */
"("           { RETURN_TOKEN(LPAREN); }
")"           { RETURN_TOKEN(RPAREN); }
"["           { RETURN_TOKEN(LBRACKET); }
"]"           { RETURN_TOKEN(RBRACKET); }
"{"           { RETURN_TOKEN(LBRACE); }
"}"           { RETURN_TOKEN(RBRACE); }
","           { RETURN_TOKEN(COMMA); }
"..."         { RETURN_TOKEN(ELLIPSIS); }
"."           { RETURN_TOKEN(DOT); }
":"           { RETURN_TOKEN(COLON); }
";"           { RETURN_TOKEN(SEMI); }

{FLOAT}       {
                  char *end = NULL;
                  double val = strtod(yytext, &end);
                  yylval.node = ast_float(val, token_position());
                  RETURN_TOKEN(FLOAT);
              }

{INT}         {
                  char *end = NULL;
                  errno = 0;
                  long long val = strtoll(yytext, &end, 10);
                  if (errno == ERANGE || val > INT32_MAX || val < INT32_MIN) {
                      fprintf(stderr,
                              "Lexical error @ %d:%d: 32-bit integer literal '%s' out of range\n",
                              yylloc.first_line, yylloc.first_column, yytext);
                      ++frontend_error_count;
                      lexer_last_bad_char = 1;
                      return BAD_CHAR;
                  }
                  yylval.node = ast_int((long)val, token_position());
                  RETURN_TOKEN(INT);
              }

{STRING}      {
                  char *clean = unescape_string(yytext + 1, yyleng - 2);
                  yylval.node = ast_string(clean, token_position());
                  free(clean);
                  RETURN_TOKEN(STRING);
              }

{CHAR}        {
                  int consumed = 0;
                  char c = unescape_char(yytext + 1, &consumed);
                  yylval.node = ast_char(c, token_position());
                  RETURN_TOKEN(CHAR);
              }

{RAW_STRING}  {
                  char *clean = malloc((size_t)(yyleng - 1));
                  if (!clean) {
                      fputs("Fatal error: out of memory in lexer.\n", stderr);
                      exit(EXIT_FAILURE);
                  }
                  memcpy(clean, yytext + 1, (size_t)(yyleng - 2));
                  clean[yyleng - 2] = '\0';
                  yylval.node = ast_string(clean, token_position());
                  free(clean);
                  RETURN_TOKEN(RAW_STRING);
              }

{ID}          {
                  yylval.node = ast_id(yytext, token_position());
                  RETURN_TOKEN(ID);
              }

{SINGLE_LINE_COMMENT}   { /* ignored */ }
{MULTILINE_COMMENT}     { /* ignored; YY_USER_ACTION updates line/column */ }
{HSPACE}                { /* ignored */ }
\n                      { /* ignored; YY_USER_ACTION updates line/column */ }

.             {
                  fprintf(stderr,
                          "Lexical error @ %d:%d: unexpected character '%s'\n",
                          yylloc.first_line, yylloc.first_column, yytext);
                  ++frontend_error_count;
                  lexer_last_bad_char = 1;
                  return BAD_CHAR;
              }

<<EOF>>       {
                  yylloc.first_line = yylloc.last_line = current_line;
                  yylloc.first_column = yylloc.last_column = current_column;
                  return 0;
              }

%%
