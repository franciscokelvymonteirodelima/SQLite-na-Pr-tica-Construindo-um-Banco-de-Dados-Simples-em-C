/*
 * Banco de Dados Simples em C
 * Implementação básica de um banco de dados em memória com persistência
 * similar ao SQLite, suportando operações INSERT e SELECT
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// ============================================================================
// DEFINIÇÕES DE CONSTANTES
// ============================================================================

#define COLUMN_USERNAME_SIZE 32
#define COLUMN_EMAIL_SIZE 255
#define TABLE_MAX_PAGES 100
#define PAGE_SIZE 4096

// Macro para calcular o tamanho de um atributo em uma struct
#define size_of_attribute(Struct, Attribute) sizeof(((Struct*)0)->Attribute)

// ============================================================================
// ENUMERAÇÕES
// ============================================================================

// Resultado da execução de comandos
typedef enum {
    EXECUTE_SUCCESS,
    EXECUTE_TABLE_FULL
} ExecuteResult;

// Resultado de meta-comandos (comandos que começam com '.')
typedef enum {
    META_COMMAND_SUCCESS,
    META_COMMAND_UNRECOGNIZED_COMMAND
} MetaCommandResult;

// Resultado da preparação de statements SQL
typedef enum {
    PREPARE_SUCCESS,
    PREPARE_SYNTAX_ERROR,
    PREPARE_UNRECOGNIZED_STATEMENT
} PrepareResult;

// Tipos de statements SQL suportados
typedef enum {
    STATEMENT_INSERT,
    STATEMENT_SELECT
} StatementType;

// ============================================================================
// ESTRUTURAS DE DADOS
// ============================================================================

// Buffer para armazenar entrada do usuário
typedef struct {
    char* buffer;
    size_t buffer_length;
    size_t input_length;
} InputBuffer;

// Estrutura que representa uma linha da tabela
typedef struct {
    uint32_t id;
    char username[COLUMN_USERNAME_SIZE];
    char email[COLUMN_EMAIL_SIZE];
} Row;

// Estrutura que representa um statement SQL
typedef struct {
    StatementType type;
    Row row_to_insert;  // Usado apenas por INSERT
} Statement;

// Estrutura que representa a tabela do banco de dados
typedef struct {
    uint32_t num_rows;
    void* pages[TABLE_MAX_PAGES];
} Table;

// ============================================================================
// CONSTANTES DE LAYOUT DA TABELA
// ============================================================================

const uint32_t ID_SIZE = size_of_attribute(Row, id);
const uint32_t USERNAME_SIZE = size_of_attribute(Row, username);
const uint32_t EMAIL_SIZE = size_of_attribute(Row, email);
const uint32_t ID_OFFSET = 0;
const uint32_t USERNAME_OFFSET = ID_OFFSET + ID_SIZE;
const uint32_t EMAIL_OFFSET = USERNAME_OFFSET + USERNAME_SIZE;
const uint32_t ROW_SIZE = ID_SIZE + USERNAME_SIZE + EMAIL_SIZE;

const uint32_t ROWS_PER_PAGE = PAGE_SIZE / ROW_SIZE;
const uint32_t TABLE_MAX_ROWS = ROWS_PER_PAGE * TABLE_MAX_PAGES;

// ============================================================================
// FUNÇÕES DE GERENCIAMENTO DE INPUT BUFFER
// ============================================================================

/*
 * Cria um novo buffer de entrada
 * Retorna: ponteiro para o buffer alocado
 */
InputBuffer* new_input_buffer() {
    InputBuffer* input_buffer = (InputBuffer*)malloc(sizeof(InputBuffer));
    input_buffer->buffer = NULL;
    input_buffer->buffer_length = 0;
    input_buffer->input_length = 0;
    return input_buffer;
}

/*
 * Exibe o prompt para o usuário
 */
void print_prompt() {
    printf("db > ");
}

/*
 * Lê a entrada do usuário e armazena no buffer
 */
void read_input(InputBuffer* input_buffer) {
    size_t bytes_read = getline(&(input_buffer->buffer), 
                                  &(input_buffer->buffer_length), 
                                  stdin);

    if (bytes_read <= 0) {
        printf("Error reading input\n");
        exit(EXIT_FAILURE);
    }

    // Remove o caractere de nova linha
    input_buffer->input_length = bytes_read - 1;
    input_buffer->buffer[bytes_read - 1] = 0;
}

/*
 * Libera a memória alocada para o buffer de entrada
 */
void close_input_buffer(InputBuffer* input_buffer) {
    free(input_buffer->buffer);
    free(input_buffer);
}

// ============================================================================
// FUNÇÕES DE GERENCIAMENTO DE TABELA
// ============================================================================

/*
 * Cria uma nova tabela vazia
 * Retorna: ponteiro para a tabela alocada
 */
Table* new_table() {
    Table* table = (Table*)malloc(sizeof(Table));
    table->num_rows = 0;
    
    // Inicializa todas as páginas como NULL
    for (uint32_t i = 0; i < TABLE_MAX_PAGES; i++) {
        table->pages[i] = NULL;
    }
    
    return table;
}

/*
 * Libera toda a memória alocada para a tabela
 */
void free_table(Table* table) {
    // Libera cada página alocada
    for (int i = 0; table->pages[i]; i++) {
        free(table->pages[i]);
    }
    free(table);
}

/*
 * Retorna um ponteiro para a posição de memória de uma linha específica
 * A página é alocada sob demanda se ainda não existir
 */
void* row_slot(Table* table, uint32_t row_num) {
    uint32_t page_num = row_num / ROWS_PER_PAGE;
    void* page = table->pages[page_num];
    
    // Aloca memória para a página apenas quando necessário
    if (page == NULL) {
        page = table->pages[page_num] = malloc(PAGE_SIZE);
    }
    
    uint32_t row_offset = row_num % ROWS_PER_PAGE;
    uint32_t byte_offset = row_offset * ROW_SIZE;
    
    return page + byte_offset;
}

// ============================================================================
// FUNÇÕES DE SERIALIZAÇÃO
// ============================================================================

/*
 * Serializa uma linha da struct Row para formato binário compacto
 * Isso permite armazenar os dados de forma eficiente em memória/disco
 */
void serialize_row(Row* source, void* destination) {
    memcpy(destination + ID_OFFSET, &(source->id), ID_SIZE);
    memcpy(destination + USERNAME_OFFSET, &(source->username), USERNAME_SIZE);
    memcpy(destination + EMAIL_OFFSET, &(source->email), EMAIL_SIZE);
}

/*
 * Desserializa dados binários de volta para a struct Row
 */
void deserialize_row(void* source, Row* destination) {
    memcpy(&(destination->id), source + ID_OFFSET, ID_SIZE);
    memcpy(&(destination->username), source + USERNAME_OFFSET, USERNAME_SIZE);
    memcpy(&(destination->email), source + EMAIL_OFFSET, EMAIL_SIZE);
}

/*
 * Imprime uma linha no formato legível
 */
void print_row(Row* row) {
    printf("(%d, %s, %s)\n", row->id, row->username, row->email);
}

// ============================================================================
// FUNÇÕES DE META-COMANDOS
// ============================================================================

/*
 * Processa meta-comandos (comandos que começam com '.')
 * Atualmente suporta apenas .exit
 */
MetaCommandResult do_meta_command(InputBuffer* input_buffer, Table* table) {
    if (strcmp(input_buffer->buffer, ".exit") == 0) {
        close_input_buffer(input_buffer);
        free_table(table);
        exit(EXIT_SUCCESS);
    } else {
        return META_COMMAND_UNRECOGNIZED_COMMAND;
    }
}

// ============================================================================
// FUNÇÕES DE PREPARAÇÃO DE STATEMENTS
// ============================================================================

/*
 * Analisa a entrada do usuário e prepara um statement SQL
 * Suporta: INSERT e SELECT
 */
PrepareResult prepare_statement(InputBuffer* input_buffer, Statement* statement) {
    // Verifica se é um INSERT
    if (strncmp(input_buffer->buffer, "insert", 6) == 0) {
        statement->type = STATEMENT_INSERT;
        
        // Faz o parse dos argumentos: insert <id> <username> <email>
        int args_assigned = sscanf(
            input_buffer->buffer, 
            "insert %d %s %s", 
            &(statement->row_to_insert.id),
            statement->row_to_insert.username, 
            statement->row_to_insert.email
        );
        
        if (args_assigned < 3) {
            return PREPARE_SYNTAX_ERROR;
        }
        
        return PREPARE_SUCCESS;
    }
    
    // Verifica se é um SELECT
    if (strcmp(input_buffer->buffer, "select") == 0) {
        statement->type = STATEMENT_SELECT;
        return PREPARE_SUCCESS;
    }

    return PREPARE_UNRECOGNIZED_STATEMENT;
}

// ============================================================================
// FUNÇÕES DE EXECUÇÃO DE STATEMENTS
// ============================================================================

/*
 * Executa um comando INSERT
 * Adiciona uma nova linha à tabela
 */
ExecuteResult execute_insert(Statement* statement, Table* table) {
    // Verifica se a tabela está cheia
    if (table->num_rows >= TABLE_MAX_ROWS) {
        return EXECUTE_TABLE_FULL;
    }

    Row* row_to_insert = &(statement->row_to_insert);

    // Serializa e armazena a linha
    serialize_row(row_to_insert, row_slot(table, table->num_rows));
    table->num_rows += 1;

    return EXECUTE_SUCCESS;
}

/*
 * Executa um comando SELECT
 * Lista todas as linhas da tabela
 */
ExecuteResult execute_select(Statement* statement, Table* table) {
    Row row;
    
    // Itera por todas as linhas e imprime
    for (uint32_t i = 0; i < table->num_rows; i++) {
        deserialize_row(row_slot(table, i), &row);
        print_row(&row);
    }
    
    return EXECUTE_SUCCESS;
}

/*
 * Roteador de execução de statements
 * Direciona para a função apropriada baseado no tipo
 */
ExecuteResult execute_statement(Statement* statement, Table* table) {
    switch (statement->type) {
        case (STATEMENT_INSERT):
            return execute_insert(statement, table);
        case (STATEMENT_SELECT):
            return execute_select(statement, table);
    }
}

// ============================================================================
// FUNÇÃO PRINCIPAL
// ============================================================================

int main(int argc, char* argv[]) {
    // Inicializa a tabela e o buffer de entrada
    Table* table = new_table();
    InputBuffer* input_buffer = new_input_buffer();
    
    // Loop principal REPL (Read-Eval-Print-Loop)
    while (true) {
        print_prompt();
        read_input(input_buffer);

        // Processa meta-comandos (comandos que começam com '.')
        if (input_buffer->buffer[0] == '.') {
            switch (do_meta_command(input_buffer, table)) {
                case (META_COMMAND_SUCCESS):
                    continue;
                case (META_COMMAND_UNRECOGNIZED_COMMAND):
                    printf("Unrecognized command '%s'\n", input_buffer->buffer);
                    continue;
            }
        }

        // Prepara o statement SQL
        Statement statement;
        switch (prepare_statement(input_buffer, &statement)) {
            case (PREPARE_SUCCESS):
                break;
            case (PREPARE_SYNTAX_ERROR):
                printf("Syntax error. Could not parse statement.\n");
                continue;
            case (PREPARE_UNRECOGNIZED_STATEMENT):
                printf("Unrecognized keyword at start of '%s'.\n",
                       input_buffer->buffer);
                continue;
        }

        // Executa o statement
        switch (execute_statement(&statement, table)) {
            case (EXECUTE_SUCCESS):
                printf("Executed.\n");
                break;
            case (EXECUTE_TABLE_FULL):
                printf("Error: Table full.\n");
                break;
        }
    }
}