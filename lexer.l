%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.tab.h"

extern int yylineno;
void yyerror(const char *msg);

%}

%option noyywrap
%option yylineno
%x COMMENT

DIGIT           [0-9]
NONZERO         [1-9]

LETTER          [a-zA-Z_]

BANGLA          [\xE0-\xEF][\x80-\xBF][\x80-\xBF]


ID_START        ({LETTER}|{BANGLA})
ID_CHAR         ({LETTER}|{DIGIT}|{BANGLA})

IDTOKEN         {ID_START}{ID_CHAR}*

INTEGER         {DIGIT}+
BANGLA_INT      {BANGLA_INTEGER}

FLOATNUM        {DIGIT}+"."{DIGIT}+

EXPONENT        [eE][+-]?{DIGIT}+

SCIENTIFIC      {FLOATNUM}{EXPONENT}

HEX             0[xX][0-9a-fA-F]+

OCTAL           0[0-7]+

BINARY          0[bB][01]+

STRING          \"([^\\\"]|\\.)*\"

CHARACTER       \'([^\\\']|\\.)\'

WHITE           [ \t\r]+

NEWLINE         \n

%%

"পূর্ণসংখ্যা"         { return INT; }
"দশমিক"           { return FLOAT_TYPE; }
"অক্ষর"            { return CHAR_TYPE; }
"স্ট্রিং"             { return STRING_TYPE; }
"বুলিয়ান"           { return BOOL_TYPE; }

"প্রিন্ট"              { return PRINT; }
"ইনপুট"            { return SCAN; }

"যদি"              { return IF; }
"নাহলে"            { return ELSE; }
"যতক্ষণ"           { return WHILE; }
"জন্য"              { return FOR; }

"ফাংশন"            { return FUNCTION; }
"ফেরত"             { return RETURN; }

"বিরতি"             { return BREAK; }
"চালিয়ে_যাও"        { return CONTINUE; }

"সত্য"            { return TRUE; }
"মিথ্যা"           { return FALSE; }

"পাওয়ার"         { return POWER; }

"=="                { return EQ; }
"!="                { return NEQ; }
">="                { return GTE; }
"<="                { return LTE; }

">"                 { return '>'; }
"<"                 { return '<'; }

"&&"                { return AND; }
"||"                { return OR; }
"!"                 { return NOT; }

"++"                { return INC; }
"--"                { return DEC; }

"+="                { return ADD_ASSIGN; }
"-="                { return SUB_ASSIGN; }
"*="                { return MUL_ASSIGN; }
"/="                { return DIV_ASSIGN; }
"%="                { return MOD_ASSIGN; }

"="                 { return '='; }

"+"                 { return '+'; }
"-"                 { return '-'; }
"*"                 { return '*'; }
"/"                 { return '/'; }
"%"                 { return '%'; }

";"                 { return ';'; }
","                 { return ','; }
":"                 { return ':'; }

"("                 { return '('; }
")"                 { return ')'; }

"{"                 { return '{'; }
"}"                 { return '}'; }

"["                 { return '['; }
"]"                 { return ']'; }

"//".*                  { }
"/*"                    { BEGIN(COMMENT); }
<COMMENT>"*/"           { BEGIN(INITIAL); }
<COMMENT>\n             { }
<COMMENT>.              { }

{SCIENTIFIC}    {
    yylval.fval = (float)atof(yytext);
    return FLOAT_LITERAL;
}

{FLOATNUM}      {
    yylval.fval = (float)atof(yytext);
    return FLOAT_LITERAL;
}

{HEX}       {
    yylval.ival = (int)strtol(yytext, NULL, 0);
    return INTEGER_LITERAL;
}

{OCTAL}     {
    yylval.ival = (int)strtol(yytext, NULL, 0);
    return INTEGER_LITERAL;
}

{BINARY}    {
    yylval.ival = (int)strtol(yytext + 2, NULL, 2);
    return INTEGER_LITERAL;
}

{INTEGER}       {
    yylval.ival = atoi(yytext);
    return INTEGER_LITERAL;
}


{STRING}   {
    int len = yyleng - 2;
    char *str = (char *)malloc(len + 1);

    memcpy(str, yytext + 1, len);
    str[len] = '\0';

    yylval.sval = str;
    return STRING_LITERAL;
}

{CHARACTER}     {
    yylval.cval = yytext[1];
    return CHAR_LITERAL;
}

{IDTOKEN}       {
    yylval.sval = strdup(yytext);
    return IDENTIFIER;
}

{WHITE}         {
    /* Ignore spaces */
}

{NEWLINE}       {
    /* yylineno updates automatically */
}

.       {
    fprintf(stderr,
            "Lexical Error (Line %d): Unknown Token \"%s\"\n",
            yylineno,
            yytext);
}

%%