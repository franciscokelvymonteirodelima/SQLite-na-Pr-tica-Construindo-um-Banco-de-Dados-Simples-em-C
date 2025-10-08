#ifndef TABLE_H
#define TABLE_H

#include <stdint.h>
#include "db_types.h"
#include "row.h"

#define TABLE_MAX_PAGES 100
#define PAGE_SIZE 4096

typedef struct {
    uint32_t num_rows;
    void* pages[TABLE_MAX_PAGES];
} Table;

// Valores derivados são calculados em tempo de execução em table.c

Table* new_table();
void free_table(Table* table);
void* row_slot(Table* table, uint32_t row_num);

ExecuteResult table_insert(Table* table, Row* row);
ExecuteResult table_select_all(Table* table);

#endif // TABLE_H

#ifndef TABLE_H
#define TABLE_H

#include <stdint.h>
#include <stddef.h>
#include "row.h"
#include "db_types.h"

#define TABLE_MAX_PAGES 100
#define PAGE_SIZE 4096

typedef struct {
    uint32_t num_rows;
    void* pages[TABLE_MAX_PAGES];
} Table;

extern const uint32_t ROWS_PER_PAGE;
extern const uint32_t TABLE_MAX_ROWS;

Table* new_table();
void free_table(Table* table);
void* row_slot(Table* table, uint32_t row_num);

ExecuteResult table_insert(Table* table, Row* row);
ExecuteResult table_select_all(Table* table);

#endif // TABLE_H


