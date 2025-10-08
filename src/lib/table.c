// Implementações da tabela
#include <stdlib.h>
#include "table.h"

static inline uint32_t compute_rows_per_page(void) {
    return PAGE_SIZE / ROW_SIZE;
}

static inline uint32_t compute_table_max_rows(void) {
    return compute_rows_per_page() * TABLE_MAX_PAGES;
}

Table* new_table() {
    Table* table = (Table*)malloc(sizeof(Table));
    table->num_rows = 0;
    for (uint32_t i = 0; i < TABLE_MAX_PAGES; i++) {
        table->pages[i] = NULL;
    }
    return table;
}

void free_table(Table* table) {
    for (int i = 0; table->pages[i]; i++) {
        free(table->pages[i]);
    }
    free(table);
}

void* row_slot(Table* table, uint32_t row_num) {
    uint32_t rows_per_page = compute_rows_per_page();
    uint32_t page_num = row_num / rows_per_page;
    void* page = table->pages[page_num];
    if (page == NULL) {
        page = table->pages[page_num] = malloc(PAGE_SIZE);
    }
    uint32_t row_offset = row_num % rows_per_page;
    uint32_t byte_offset = row_offset * ROW_SIZE;
    return (char*)page + byte_offset;
}

ExecuteResult table_insert(Table* table, Row* row) {
    uint32_t table_max_rows = compute_table_max_rows();
    if (table->num_rows >= table_max_rows) {
        return EXECUTE_TABLE_FULL;
    }
    serialize_row(row, row_slot(table, table->num_rows));
    table->num_rows += 1;
    return EXECUTE_SUCCESS;
}

ExecuteResult table_select_all(Table* table) {
    Row temp;
    for (uint32_t i = 0; i < table->num_rows; i++) {
        deserialize_row(row_slot(table, i), &temp);
        print_row(&temp);
    }
    return EXECUTE_SUCCESS;
}

