#ifndef _AST_PRINTER_H
#define _AST_PRINTER_H

#include <stdio.h>

#include "ast.h"

void print_expression(FILE *file, struct ast_expression *expr);

void print_statement(FILE *file, struct ast_statement *stmt);

void print_ast(FILE *file, struct ast_declaration *head);

#endif /* _AST_PRINTER_H */
