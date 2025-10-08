#!/bin/bash

# Para executar: dê permissão e rode este arquivo
# chmod +x run_tests.sh
# ./run_tests.sh

echo "=== Iniciando Bateria de Testes ==="
echo ""

# Teste 1: INSERT e SELECT básico
echo "Teste 1: INSERT e SELECT básico"
{
    echo "insert 1 joao joao@email.com"
    echo "insert 2 maria maria@email.com"
    echo "select"
    echo ".exit"
} | ./output/main

echo ""
# Teste 2: Comandos inválidos
echo "Teste 2: Comandos inválidos"
{
    echo ".help"
    echo "delete from table"
    echo "insert erro"
    echo ".exit"
} | ./output/main

echo ""

# Teste 3: SELECT em tabela vazia
echo "Teste 3: SELECT em tabela vazia"
{
    echo "select"
    echo ".exit"
} | ./output/main

echo ""

# Teste 4: Muitos INSERTs e SELECT
echo "Teste 4: Muitos INSERTs e SELECT"
{
    for i in $(seq 1 10); do
        echo "insert $i user$i user$i@example.com"
    done
    echo "select"
    echo ".exit"
} | ./output/main

echo ""

# Teste 5: Espaços extras e trims
echo "Teste 5: Espaços extras e trims"
{
    echo "   insert  99   teste   teste@example.com   "
    echo "   select   "
    echo ".exit"
} | ./output/main

echo ""

# Teste 6: Case sensitivity básico
echo "Teste 6: Case sensitivity"
{
    echo "INSERT 1 A a@example.com"
    echo "Select"
    echo ".exit"
} | ./output/main

echo ""

# Teste 7: Mais comandos inválidos
echo "Teste 7: Mais comandos inválidos"
{
    echo ".versao"
    echo "update 1 set name=x"
    echo "insert"
    echo ".exit"
} | ./output/main

echo ""
echo "=== Testes Concluídos ==="