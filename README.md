# Estruturas de Dados em C

Implementação de estruturas de dados fundamentais em linguagem C, desenvolvida como trabalho acadêmico da disciplina de Programação Avançada e Estrutura de Dados (PAED), do curso de Análise e Desenvolvimento de Sistemas da Universidade de São Caetano do Sul (USCS).

O projeto tem como objetivo compreender, na prática, o funcionamento das estruturas de dados, explorando conceitos como ponteiros, alocação dinâmica de memória e manipulação de nós, sem depender de estruturas prontas de bibliotecas externas.

## Estruturas implementadas

| Estrutura | Funcionamento | Operações disponíveis |
| --- | --- | --- |
| Lista simplesmente ligada (Linked List) | Nós conectados por ponteiros | Inserção no início e no final, busca, remoção por valor e listagem |
| Pilha (Stack) | LIFO — último a entrar, primeiro a sair | Empilhar, desempilhar, consultar o topo e verificar se está vazia |
| Fila (Queue) | FIFO — primeiro a entrar, primeiro a sair | Enfileirar, desenfileirar, listar elementos e verificar se está vazia |

A árvore binária de busca (BST) também está prevista no menu principal, mas ainda não foi implementada nesta versão.

## Conceitos aplicados

- Estruturas (`struct`) e tipos definidos com `typedef`;
- Ponteiros e ponteiros duplos para manipulação de nós;
- Alocação e liberação dinâmica de memória com `malloc()` e `free()`;
- Implementação manual de listas, pilhas e filas;
- Organização do código em funções com responsabilidades específicas;
- Interface interativa via terminal (CLI).

## Como executar

**Pré-requisitos:** um compilador C, como o GCC, e um terminal.

No diretório do projeto, compile o arquivo-fonte:

```bash
gcc -std=c11 main.c -o estruturas
```

Em seguida, execute o programa (Linux/macOS):

```bash
./estruturas
```

Caso o arquivo tenha sido mantido com o nome original `main(1).c`, utilize `gcc -std=c11 "main(1).c" -o estruturas` na etapa de compilação.

## Interface do programa

```text
=======================================
            MENU PRINCIPAL
=======================================
Bem vindo!
Com qual estrutura de dados deseja trabalhar?
[1] - Lista Ligada
[2] - Pilha
[3] - Fila
[4] - Árvore binária de busca(WIP!)
[0] - Sair
```

Cada estrutura possui um submenu próprio para realizar suas operações. Os elementos armazenados são números inteiros e permanecem em memória durante o uso do submenu. Ao retornar ao menu principal, a memória da estrutura é liberada e seus dados são descartados.

## Organização do código

Toda a implementação está concentrada em um único arquivo C, dividido em seções para cada estrutura de dados e para os menus de interação. As funções possuem comentários explicando seu funcionamento, seus parâmetros e seus retornos, quando aplicável.

O programa utiliza apenas as bibliotecas padrão `stdio.h`, `stdlib.h` e `stdbool.h`, sem dependências externas.

## Autores

- Vitor Henrique Gomes Lourenço
- João Pedro dos Santos Fonseca

Projeto acadêmico — Universidade de São Caetano do Sul (USCS).
