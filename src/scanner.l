%option nodefault
%option nounput
%option noyywrap

%{
#include <stdio.h>

#include "parser.tab.h"

void count(void);
void comment(void);
int check_type(void);
%}

D			[0-9]
L			[a-zA-Z_]
H			[a-fA-F0-9]
E			([Ee][+-]?{D}+)
P			([Pp][+-]?{D}+)
FS			(f|F|l|L)
IS			((u|U)|(u|U)?(l|L|ll|LL)|(l|L|ll|LL)(u|U))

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


{L}({L}|{D})*		{ count(); return check_type(); }

0[xX]{H}+{IS}?		{ count(); return CONSTANT; }
0[0-7]*{IS}?		{ count(); return CONSTANT; }
[1-9]{D}*{IS}?		{ count(); return CONSTANT; }
L?'(\\.|[^\\'\n])+'	{ count(); return CONSTANT; }

{D}+{E}{FS}?		{ count(); return CONSTANT; }
{D}*"."{D}+{E}?{FS}?	{ count(); return CONSTANT; }
{D}+"."{D}*{E}?{FS}?	{ count(); return CONSTANT; }
0[xX]{H}+{P}{FS}?	{ count(); return CONSTANT; }
0[xX]{H}*"."{H}+{P}{FS}?	{ count(); return CONSTANT; }
0[xX]{H}+"."{H}*{P}{FS}?	{ count(); return CONSTANT; }

L?\"(\\.|[^\\"\n])*\"	{ count(); return STRING_LITERAL; }


"/*"			{ comment(); }
"//"[^\n]*		{ /* consume single-line comment */ }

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
