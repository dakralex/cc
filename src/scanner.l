%option nodefault
%option nounput
%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "parser.tab.h"

void count(void);
void comment(void);
int check_type(void);

long long to_intval(const char *nptr, int base);
long double to_floatval(const char *nptr);
char to_charval(const char *str);
char *to_strval(const char *str);
%}

/* octal, decimal, non-zero, and hexadecimal digits */
O			[0-7]
D			[0-9]
N			[1-9]
H			[a-fA-F0-9]

/* alphabetic and underscore letters */
L			[a-zA-Z_]

/* unsigned, long, and long long integer sub-suffixes */
UIS			(u|U)
LIS			(l|ll|L|LL)

/* integer and floating-point suffixes */
IS			({UIS}|{UIS}?{LIS}|{LIS}{UIS})
FS			(f|F|l|L)

/* exponent and binary exponent suffixes */
ES			[eE][+-]?{D}+
PS			[pP][+-]?{D}+

/* identifier */
ID			{L}({L}|{D})*

/* octal, decimal, and hexadecimal integer constants */
OICONST			0{O}*{IS}?
DICONST			{N}{D}*{IS}?
HICONST			0[xX]{H}+{IS}?

/* decimal floating-point constants */
DEFCONST		{D}+{ES}{FS}?
DZFCONST		{D}*"."{D}+{ES}?{FS}?
DPFCONST		{D}+"."{D}*{ES}?{FS}?

/* hexadecimal floating-point constants */
HEFCONST		0[xX]{H}+{PS}{FS}?
HZFCONST		0[xX]{H}*"."{H}+{PS}{FS}?
HPFCONST		0[xX]{H}+"."{H}*{PS}{FS}?

/* character constant and string literal */
CCONST			L?'(\\.|[^\\'\n])+'
STRLIT			L?\"(\\.|[^\\"\n])*\"

/* single-line and multi-line comments */
SLCOMMENT		"//"[^\n]*
/* TODO change to comment() function */
MLCOMMENT		"/*"

%%

"typedef"		{ count(); return TYPEDEF; }
"extern"		{ count(); return EXTERN; }
"static"		{ count(); return STATIC; }
"auto"			{ count(); return AUTO; }
"register"		{ count(); return REGISTER; }

"void"			{ count(); return VOID; }
"char"			{ count(); return CHAR; }
"short"			{ count(); return SHORT; }
"int"			{ count(); return INT; }
"long"			{ count(); return LONG; }
"float"			{ count(); return FLOAT; }
"double"		{ count(); return DOUBLE; }

"_Bool"			{ count(); return BOOL; }
"_Complex"		{ count(); return COMPLEX; }
"_Imaginary"		{ count(); return IMAGINARY; }

"signed"		{ count(); return SIGNED; }
"unsigned"		{ count(); return UNSIGNED; }

"struct"		{ count(); return STRUCT; }
"union"			{ count(); return UNION; }
"enum"			{ count(); return ENUM; }

"const"			{ count(); return CONST; }
"restrict"		{ count(); return RESTRICT; }
"volatile"		{ count(); return VOLATILE; }

"inline"		{ count(); return INLINE; }

"case"			{ count(); return CASE; }
"default"		{ count(); return DEFAULT; }

"if"			{ count(); return IF; }
"else"			{ count(); return ELSE; }
"switch"		{ count(); return SWITCH; }

"while"			{ count(); return WHILE; }
"do"			{ count(); return DO; }
"for"			{ count(); return FOR; }

"goto"			{ count(); return GOTO; }
"continue"		{ count(); return CONTINUE; }
"break"			{ count(); return BREAK; }
"return"		{ count(); return RETURN; }


"->"			{ count(); return PTR_OP; }
"++"			{ count(); return INC_OP; }
"--"			{ count(); return DEC_OP; }
"sizeof"		{ count(); return SIZEOF; }

"<<"			{ count(); return SHL_OP; }
">>"			{ count(); return SHR_OP; }

"<="			{ count(); return LE_OP; }
">="			{ count(); return GE_OP; }

"=="			{ count(); return EQ_OP; }
"!="			{ count(); return NE_OP; }

"&&"			{ count(); return AND_OP; }
"||"			{ count(); return OR_OP; }


"..."			{ count(); return ELLIPSIS; }


"*="			{ count(); return MUL_ASSIGN; }
"/="			{ count(); return DIV_ASSIGN; }

"%="			{ count(); return MOD_ASSIGN; }

"+="			{ count(); return ADD_ASSIGN; }
"-="			{ count(); return SUB_ASSIGN; }

"<<="			{ count(); return SHL_ASSIGN; }
">>="			{ count(); return SHR_ASSIGN; }

"&="			{ count(); return AND_ASSIGN; }
"^="			{ count(); return XOR_ASSIGN; }
"|="			{ count(); return OR_ASSIGN; }


("{"|"<%")		{ count(); return '{'; }
("}"|"%>")		{ count(); return '}'; }
"("			{ count(); return '('; }
")"			{ count(); return ')'; }
("["|"<:")		{ count(); return '['; }
("]"|":>")		{ count(); return ']'; }


"!"			{ count(); return '!'; }
"%"			{ count(); return '%'; }
"&"			{ count(); return '&'; }
"*"			{ count(); return '*'; }
"+"			{ count(); return '+'; }
","			{ count(); return ','; }
"-"			{ count(); return '-'; }
"."			{ count(); return '.'; }
"/"			{ count(); return '/'; }
":"			{ count(); return ':'; }
";"			{ count(); return ';'; }
"<"			{ count(); return '<'; }
"="			{ count(); return '='; }
">"			{ count(); return '>'; }
"?"			{ count(); return '?'; }
"^"			{ count(); return '^'; }
"|"			{ count(); return '|'; }
"~"			{ count(); return '~'; }


{ID}			{ count(); yylval.strval = to_strval(yytext); return check_type(); }

{OICONST}		{ count(); yylval.intval = to_intval(yytext, 8); return INT_CONSTANT; }
{DICONST}		{ count(); yylval.intval = to_intval(yytext, 10); return INT_CONSTANT; }
{HICONST}		{ count(); yylval.intval = to_intval(yytext, 16); return INT_CONSTANT; }

{DEFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }
{DZFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }
{DPFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }

{HEFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }
{HZFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }
{HPFCONST}		{ count(); yylval.floatval = to_floatval(yytext); return FLOAT_CONSTANT; }

{CCONST}		{ count(); yylval.charval = to_charval(yytext); return CHAR_CONSTANT; }
{STRLIT}		{ count(); yylval.strval = to_strval(yytext); return STRING_LITERAL; }


{MLCOMMENT}		{ comment(); }
{SLCOMMENT}		{ /* consume single-line comment */ }

[ \t\v\n\f]		{ count(); }
.			{ /* ignore bad characters */ }

%%

int column = 0;

void count(void)
{
	int i;

	for (i = 0; yytext[i] != '\0'; i++)
		if (yytext[i] == '\n')
			column = 0;
		else if (yytext[i] == '\t')
			column += 8 - (column % 8);
		else
			column++;
}

void comment(void)
{
	char c, prev = 0;

	while ((c = input()) != EOF) {
		if (c == '/' && prev == '*')
			return;
		prev = c;
	}

	printf("unterminated comment");
}

int check_type(void)
{
	/*
	* TODO check whether identifier is a type definition name
	*
	*	if (yytext == type_name)
	*		return TYPE_NAME;
	*
	*	return IDENTIFIER;
	*/

	return IDENTIFIER;
}

long long to_intval(const char *nptr, int base)
{
	long long result;
	char *endptr;

	/* TODO Handle integer suffixes + possible types */

	result = strtol(nptr, &endptr, base);

	/* TODO error handling */

	return result;
}

long double to_floatval(const char *nptr)
{
	long double result;
	char *endptr;

	/* TODO Handle float suffixes + possible types */

	result = strtod(nptr, &endptr);

	/* TODO error handling */

	return result;
}

char to_charval(const char *str)
{
	char result;

	/* value is the character between the apostrophes, e.g. 'v'. */
	result = str[1];

	/* TODO error handling */

	return result;
}

char *to_strval(const char *str)
{
	char *result;
	size_t length;

	/* TODO length could probably be a parameter */
	length = strlen(str);
	result = calloc(length + 1, sizeof(char));

	result = strncpy(result, str, length);
	result[length] = '\0';

	return result;
}
