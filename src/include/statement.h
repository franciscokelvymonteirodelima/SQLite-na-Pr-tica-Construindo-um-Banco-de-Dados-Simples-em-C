#ifndef STATEMENT_H
#define STATEMENT_H

#include "db_types.h"
#include "row.h"
#include "table.h"
#include "input.h"

typedef struct {
    StatementType type;
    Row row_to_insert;
} Statement;

PrepareResult prepare_statement(InputBuffer* input_buffer, Statement* statement);
ExecuteResult execute_statement(Statement* statement, Table* table);

#endif // STATEMENT_H


