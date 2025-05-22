#ifndef _IR_PRINTER_H
#define _IR_PRINTER_H

#include <stdio.h>

#include "ir.h"

void print_ir_tuple(FILE *file, struct ccir_tuple *tuple);
void print_ir_listing(FILE *file, struct ccir_tuple *head);

#endif /* _IR_PRINTER_H */
