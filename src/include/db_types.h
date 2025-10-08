#ifndef DB_TYPES_H
#define DB_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Resultados de execução de comandos
typedef enum {
    EXECUTE_SUCCESS,
    EXECUTE_TABLE_FULL
} ExecuteResult;

// Resultados de meta-comandos
typedef enum {
    META_COMMAND_SUCCESS,
    META_COMMAND_UNRECOGNIZED_COMMAND
} MetaCommandResult;

// Resultados de preparação de statements
typedef enum {
    PREPARE_SUCCESS,
    PREPARE_SYNTAX_ERROR,
    PREPARE_UNRECOGNIZED_STATEMENT
} PrepareResult;

// Tipos de statements suportados
typedef enum {
    STATEMENT_INSERT,
    STATEMENT_SELECT
} StatementType;

#endif // DB_TYPES_H



