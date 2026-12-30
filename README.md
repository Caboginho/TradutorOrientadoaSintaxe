# Tradutor Orientado a Sintaxe

Tradutor didático de expressões aritméticas infixas para notação pós-fixa. O parser usa precedência de multiplicação/divisão sobre soma/subtração e respeita parênteses.

## Requisitos

- GCC ou outro compilador C++17.

## Compilar e executar no Windows

Com MSYS2 UCRT64 e o terminal aberto nesta pasta:

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic pratica01_TradutorOrientadoaSintaxe.cpp -o build/tradutor.exe
./build/tradutor.exe
```

Digite uma expressão por linha. Exemplo: `3 + 4 * (2 - 1)` produz `3 4 2 1 - * +`. O programa continua aceitando linhas até o fim da entrada.

## Documentação

Diagramas UML de casos de uso e de classes estão em [`docs/uml`](docs/uml/).
