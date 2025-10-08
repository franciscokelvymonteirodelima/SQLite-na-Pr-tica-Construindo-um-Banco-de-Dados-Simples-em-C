# SQLite na Prática: Construindo um Banco de Dados Simples em C

## Visão Geral

Este repositório contém a implementação de um banco de dados simplificado, construído do zero em C. O objetivo é fornecer uma compreensão prática da arquitetura e dos conceitos internos de um SGBD, emulando funcionalidades básicas do SQLite.

## Funcionalidades Implementadas

- **Buffer de Entrada**: leitura e armazenamento de comandos.
- **Parser de Comandos**: `insert <id> <username> <email>` e `select`.
- **Executor**: execução de `INSERT` e `SELECT` sobre tabela em páginas.
- **Meta-comandos**: `.exit` para encerrar.
- **REPL**: prompt interativo `db >`.

## Estrutura do Projeto

```
.
├── Makefile
├── output/                # binários gerados (ignorado pelo git)
├── run_tests.sh           # bateria de testes via CLI
├── src/
│   ├── app/
│   │   └── main.c         # entrada do programa
│   ├── include/           # headers públicos
│   │   ├── db_types.h
│   │   ├── input.h
│   │   ├── meta.h
│   │   ├── row.h
│   │   ├── statement.h
│   │   └── table.h
│   └── lib/               # implementação dos módulos
│       ├── input.c
│       ├── meta.c
│       ├── row.c
│       ├── statement.c
│       └── table.c
└── README.md
```

## Como Compilar e Executar

Pré-requisitos:
- GCC/Clang e Make

Comandos principais:
```bash
make            # compila e gera ./output/main
make test       # executa a bateria de testes (run_tests.sh)
./output/main   # executa o REPL manualmente
make clean      # remove objetos e binários
```

Notas de compilação:
- O projeto utiliza `-std=c11 -Wall -Wextra -O2` e `-D_GNU_SOURCE` (para `getline`).
- Includes estão em `src/include` (já configurado no Makefile com `-Isrc/include`).

## Uso

Exemplo interativo:
```text
db > insert 1 joao joao@email.com
db > insert 2 maria maria@email.com
db > select
(1, joao, joao@email.com)
(2, maria, maria@email.com)
Executed.
db > .exit
```

Observações do parser:
- Comandos válidos em minúsculas e sem espaços extras no início/fim.
- Entradas com espaços excedentes ou `INSERT/Select` em maiúsculas não são reconhecidas no parser atual.

## Testes Automatizados

Execute:
```bash
make test
```
O script `run_tests.sh` valida operações básicas (INSERT/SELECT), entradas inválidas, múltiplos inserts e casos com espaços/maiusculização (espera-se rejeição).

## Licença

MIT. Veja `LICENSE`.
