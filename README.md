# SQLite na Prática: Construindo um Banco de Dados Simples em C

## Visão Geral

Este repositório contém a implementação de um banco de dados simplificado, construído do zero em C. O objetivo deste projeto é fornecer uma compreensão prática da arquitetura e dos conceitos internos de um Sistema de Gerenciamento de Banco de Dados (SGBD), emulando as funcionalidades básicas do SQLite.

## Funcionalidades Implementadas

*   **Buffer de Entrada:** Implementação de um buffer para armazenar comandos SQL inseridos pelo usuário.
*   **Análise de Comandos:** Reconhecimento e preparação de comandos SQL do tipo `INSERT` e `SELECT`.
*   **Execução de Comandos:** Simulação da execução dos comandos `INSERT` e `SELECT`.
*   **Comandos Meta:** Suporte para comandos como `.exit` para encerrar a aplicação.
*   **Prompt Interativo:** Interface de linha de comando (CLI) para interação com o banco de dados.

## Estrutura do Projeto

O projeto é composto pelos seguintes arquivos:

*   `main.c`: Contém a lógica principal do banco de dados, incluindo a leitura da entrada do usuário, preparação e execução dos comandos SQL.
*   `LICENSE`: Arquivo contendo os termos da licença MIT.
*   `README.md`: Este arquivo, que fornece informações sobre o projeto.
*   `.vscode/`: Pasta contendo configurações para o Visual Studio Code, incluindo configurações de build e debug.

## Como Compilar e Executar

Para compilar e executar o projeto, siga as instruções abaixo:

1.  **Pré-requisitos:**
    *   GCC (GNU Compiler Collection)
    *   Make (Opcional, para automatizar o processo de compilação)

2.  **Compilação:**

    *   Utilizando o GCC diretamente:

        ```bash
        gcc main.c -o output/main
        ```

    *   Opcionalmente, você pode criar um arquivo `Makefile` para automatizar a compilação.

3.  **Execução:**

    ```bash
    ./output/main
    ```

    Isso iniciará o banco de dados e exibirá o prompt `db >`.

## Utilização

Após a execução, o programa apresentará o prompt `db >`. Você pode inserir comandos SQL suportados ou meta-comandos.

*   **Comandos SQL:**
    *   `insert`: Simula a inserção de dados.
    *   `select`: Simula a seleção de dados.
*   **Meta-Comandos:**
    *   `.exit`: Encerra o programa.

Exemplo:
```sql
db > insert into tabela_exemplo values (1, 'dados de exemplo');
db > select * from tabela_exemplo;
```

## Testes Automatizados (`run_tests.sh`)

Este repositório inclui um script de testes automatizados para validar rapidamente as funcionalidades básicas do banco de dados via CLI.

### Pré-requisitos

* Binário compilado disponível em `./output/main` (veja a seção "Como Compilar e Executar").
* Permissão de execução no script de testes.

### Como executar

```bash
chmod +x run_tests.sh
./run_tests.sh
```

### O que é testado

* INSERT e SELECT básicos.
* Tratamento de comandos inválidos (ex.: `.help`, `delete ...`, `insert` sem argumentos).
* SELECT em tabela vazia.
* Múltiplos INSERTs seguidos de SELECT (verificação de múltiplas linhas).
* Casos com espaços extras e variações de maiúsculas/minúsculas (atualmente rejeitados pelo parser atual).

As saídas esperadas incluem mensagens como `Executed.`, listagem de linhas inseridas no formato `(id, username, email)`, e mensagens de erro adequadas para entradas inválidas.
