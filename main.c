/*
==============================================================================

UNIVERSIDADE DE SÃO CAETANO DO SUL

AF02 | Programação Avançada e Estrutura de Dados | CST em Análise e Desenvolvimento de Sistemas

Pesquisa e implementação: listas ligadas, pilhas, filas e árvores em C

Integrantes do grupo:

Vitor Henrique Gomes Lourenço - 8202225

João Pedro dos Santos Fonseca  - 8081860

==============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*
==============================================================================
                                LISTA LIGADA
==============================================================================
*/


typedef struct No {

    int valor;
    struct No* prox;

} No;

/*
===================Função listaInserirInicio===================

Recebe um ponteiro para o ponteiro do início da lista e o valor a ser inserido. Aloca um novo nó com malloc(), verifica se
a alocação funcionou, guarda o valor no nó e faz o prox dele apontar para o antigo primeiro nó. Por fim, atualiza o início
da lista para o novo nó.

Retorna 1 quando sucesso e 0 quando há falha

*/
int listaInserirInicio(No** head, int value){

    No* novoNo = malloc(sizeof(No));

    if(novoNo== NULL){
        return 0;
    }

    novoNo->valor = value;
    novoNo->prox = *head;

    *head = novoNo;

    return 1;
}
/*
===================Função listaInserirFinal===================

Recebe um ponteiro para o ponteiro do início da lista e o valor a ser inserido. Aloca um novo nó com malloc() e verifica se
a alocação funcionou. Se a lista estiver vazia, o novo nó passa a ser o início. Caso contrário, percorre a lista até o
último nó e liga o prox dele ao novo nó, que recebe NULL em seu prox.

Retorna 1 quando sucesso e 0 quando há falha

*/
int listaInserirFinal(No** head, int value){
    No* atual = *head;

    No* novoNo = malloc(sizeof(No));

    if(novoNo == NULL){
        return 0;
    }

    novoNo->valor = value;
    novoNo->prox = NULL;

    if(*head == NULL){
        *head = novoNo;
        return 1;
    }

    while(atual->prox != NULL){
        atual = atual->prox;
    }

    atual->prox = novoNo;

    return 1;
    
}
/*
===================Função listaMostrarTodos===================

Percorre a lista ligada do início ao fim e exibe o índice e o valor de cada nó.

*/
void listaMostrarTodos(No* head){
    No* atual = head;
    int index = 0;
    printf("\n===================\n");
    printf(" Valores da lista: ");
    printf("\n===================\n");

    while(atual != NULL){
        printf("Valor %d - %d\n", index, atual->valor);
        atual = atual->prox;
        index++;
    }
}
/*
===================Função listaBuscarValor===================

Percorre a lista ligada comparando o valor de cada nó com o valor procurado, e exibe uma mensagem informando se ele foi
encontrado ou não.

Retorna 1 quando encontra o valor e 0 quando não encontra

*/
int listaBuscarValor(No* head, int valor){

    No* atual = head;

    while(atual != NULL){
        if(atual->valor == valor){
            printf("Valor %d encontrado na lista!", atual->valor);
            return 1;
        }
        atual = atual->prox;
    }

    printf("Valor não encontrado na lista...");
    return 0;
}
/*
===================Função listaRemoverValor===================

Recebe um ponteiro para o ponteiro do início da lista e o valor a ser removido. Se a lista estiver vazia, exibe uma mensagem
e encerra. Caso contrário, procura o primeiro nó com o valor informado, religa o nó anterior ao nó seguinte (ou atualiza
o início da lista, se for o primeiro) e libera a memória do nó removido com free().

Retorna 1 quando o valor é removido e 0 quando a lista está vazia ou o valor não é encontrado

*/
int listaRemoverValor(No** head, int valor){
    No* atual = *head;

    No* noRemovido = NULL;

    if(atual == NULL){
        printf("A lista ligada está vazia");
        return 0;
    }

    while(atual != NULL){
        if(atual->valor == valor){
            *head = atual->prox;
            noRemovido = atual;
            break;
        }

        if(atual->prox != NULL && atual->prox->valor == valor){
            noRemovido = atual->prox;
            atual->prox = atual->prox->prox;
            break;
        }
        
        atual = atual->prox;
    }

    if(noRemovido == NULL){
        return 0;
    }

    free(noRemovido);
    return 1;

}
/*
===================Função liberarLista===================

Percorre toda a lista ligada liberando cada nó com free(). O ponteiro para o próximo nó é guardado antes de liberar o atual,
para não perder o restante da lista. Usada ao sair do menu da lista para evitar vazamento de memória.

*/
void liberarLista(No* head){
    while(head != NULL){
        No* proximo = head->prox;
        free(head);
        head = proximo;
    }
}

/*
==============================================================================
                                  PILHAS
==============================================================================
*/


typedef struct NoPilha{
    int valor;
    struct NoPilha* prox;
} NoPilha;
/*
===================Função pilhaEmpilhar===================

Recebe um ponteiro para o ponteiro do topo da pilha e o valor a ser empilhado. Aloca um novo nó com malloc(), verifica se
a alocação funcionou e o coloca no topo, fazendo seu prox apontar para o antigo topo. Se a pilha estiver vazia, o prox do
novo nó recebe NULL.

Retorna 1 quando sucesso e 0 quando há falha

*/
int pilhaEmpilhar(NoPilha** head, int valor){

    NoPilha* atual = *head;


    if (atual == NULL){
        atual = malloc(sizeof(NoPilha));

        if (atual == NULL){
            return 0;
        }

        atual->valor = valor;
        atual->prox = NULL;

        *head = atual;

        return 1;
    }

    if(atual != NULL){
        NoPilha* novoNo = malloc(sizeof(NoPilha));

        if (novoNo == NULL){
            return 0;
        }
        novoNo->valor = valor;
        novoNo->prox = *head; 

        *head = novoNo;

        return 1;
    }
}
/*
===================Função pilhaDesempilhar===================

Remove o nó do topo da pilha: faz o topo apontar para o nó seguinte e libera a memória do nó removido com free().

Retorna 1 quando sucesso e 0 quando a pilha está vazia

*/
int pilhaDesempilhar(NoPilha** head){

    NoPilha* topoPilha = *head;

    if (topoPilha == NULL){
        return 0;
    }

    *head = topoPilha->prox;

    free(topoPilha);

    return 1;
}
/*
===================Função pilhaMostrarTopo===================

Exibe o valor que está no topo da pilha, sem removê-lo. Se a pilha estiver vazia, exibe uma mensagem avisando.

Retorna 1 quando há um valor no topo e 0 quando a pilha está vazia

*/
int pilhaMostrarTopo(NoPilha** head){
    NoPilha* topoPilha = *head;

    if (topoPilha == NULL){
        printf("########################");
        printf("\n\nA pilha está vazia!!!!!!\n\n");
        printf("########################");
        return 0;
    } else{
        printf("##########################");
        printf("\n\nValor no topo da pilha: %d\n\n", topoPilha->valor);
        printf("##########################");
        return 1;
    }

}
/*
===================Função pilhaEstaVazia===================

Verifica se a pilha está vazia, ou seja, se o ponteiro do topo é NULL.

Retorna true quando a pilha está vazia e false quando possui itens

*/
bool pilhaEstaVazia(NoPilha** head){
    return *head == NULL;
}
/*
===================Função liberarPilha===================

Percorre toda a pilha liberando cada nó com free(). O ponteiro para o próximo nó é guardado antes de liberar o atual,
para não perder o restante da pilha. Usada ao sair do menu da pilha para evitar vazamento de memória.

*/
void liberarPilha(NoPilha* head){
    while(head != NULL){
        NoPilha* proximo = head->prox;
        free(head);
        head = proximo;
    }
}
/*
==============================================================================
                                  FILAS
==============================================================================
*/

typedef struct NoFila {
    int valor;
    struct NoFila* prox;
} NoFila;

typedef struct Fila{
    NoFila* inicio;
    NoFila* fim;
} Fila;
/*
===================Função filaEnfileirar===================

Recebe um ponteiro para a fila (que guarda o início e o fim) e o valor a ser inserido. Aloca um novo nó com malloc() e
verifica se a alocação funcionou. Se a fila estiver vazia, o novo nó passa a ser o início e o fim. Caso contrário, o prox do
antigo último nó aponta para o novo nó, que passa a ser o fim, sem precisar percorrer a fila.

Retorna 1 quando sucesso e 0 quando há falha

*/
int filaEnfileirar(Fila* fila, int valor){

    NoFila* novoNo = malloc(sizeof(NoFila));
    
    if(novoNo == NULL){
        return 0;
    }

    novoNo->valor = valor;
    novoNo->prox = NULL;

    if (fila->inicio == NULL){
        fila->inicio = novoNo;
        fila->fim = novoNo;
        return 1;
    }else{
        fila->fim->prox = novoNo;
        fila->fim = novoNo;
    }

    return 1;
}
/*
===================Função filaDesenfileirar===================

Remove o nó do início da fila: faz o início apontar para o nó seguinte e libera a memória do nó removido com free(). Se a
fila ficar vazia após a remoção, o fim também recebe NULL. Se a fila já estiver vazia, exibe uma mensagem avisando.

Retorna 1

*/
int filaDesenfileirar(Fila* fila){

    if(fila->inicio == NULL){
        printf("\n############################\n");
        printf("Não há mais itens na fila...");
        printf("\n############################\n");
        return 1;
    }

    NoFila* noRemovido = fila->inicio;

    fila->inicio = noRemovido->prox;

    if(fila->inicio == NULL){
        fila->fim = NULL;
    }

    free(noRemovido);

    return 1;
}
/*
===================Função filaMostrarTodos===================

Percorre a fila do início ao fim e exibe o índice e o valor de cada nó, sem removê-los.

*/
void filaMostrarTodos(Fila* fila){
    NoFila* atual = fila->inicio;
    int index = 0;
    printf("\n===================\n");
    printf(" Valores da fila ");
    printf("\n===================\n");

    while(atual != NULL){
        printf("Valor %d - %d\n", index, atual->valor);
        atual = atual->prox;
        index++;
    }
}
/*
===================Função FilaEstaVazia===================

Verifica se a fila está vazia, ou seja, se o ponteiro do início é NULL.

Retorna true quando a fila está vazia e false quando possui itens

*/
bool FilaEstaVazia(Fila* fila){
    return fila->inicio == NULL;
}
/*
===================Função liberarFila===================

Percorre toda a fila liberando cada nó com free(). O ponteiro para o próximo nó é guardado antes de liberar o atual,
para não perder o restante da fila. Ao final, define início e fim como NULL. Usada ao sair do menu da fila para evitar
vazamento de memória.

*/
void liberarFila(Fila* fila){
    NoFila* atual = fila->inicio;
    while(atual != NULL){
        NoFila* proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    fila->inicio = NULL;
    fila->fim = NULL;
}
/*
==============================================================================
                            MENUS DE EXIBIÇÃO
==============================================================================
*/

/*
===================Função menuLista===================

Exibe o menu da lista ligada e cria uma lista vazia. Repete até o usuário escolher retornar, chamando a função
correspondente a cada opção (inserir no início, inserir no fim, buscar, remover e listar). Ao sair, libera toda a lista.

Retorna 0 ao sair

*/
int menuLista(){
    int menuSelecionado;
    int valor;

    No* listaLigada = NULL;

    while(1){
        printf("\n===================================\n");
        printf("            LISTA LIGADA           ");
        printf("\n===================================\n");
        printf("\nO que deseja fazer com sua lista ligada?\n");
        printf("(1) - Inserir no ínicio\n(2) - Inserir no Fim\n");
        printf("(3) - Buscar Valor\n(4) - Remover Valor\n(5) - Listar todos\n(0) - Retornar\n");
        printf("\n------------------------------\nOpcao Selecionada: ");
        scanf("%d",  &menuSelecionado);
        printf("------------------------------\n");
        
        switch(menuSelecionado){
            case 1:
                printf("\n\nQual valor deseja inserir no começo da lista?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");    
                listaInserirInicio(&listaLigada, valor);
                break;

            case 2:
                printf("\n\nQual valor deseja inserir no final da lista?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");    
                listaInserirFinal(&listaLigada, valor);
                break;
            case 3:
                printf("\n\nQual valor deseja procurar na lista?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");    
                listaBuscarValor(listaLigada, valor);
                break;

            case 4:
                printf("\n\nQual valor deseja remover da lista?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");    
                listaRemoverValor(&listaLigada, valor);
                break;

            case 5:
                listaMostrarTodos(listaLigada);
                break;

            case 0:
                printf("Retornando ao menu principal, sua lista ligada foi perdida...\n");
                liberarLista(listaLigada);
                return 0;
            
            default:
                printf("Opção inválida");
                break;
        }
    }
}
/*
===================Função menuPilha===================

Exibe o menu da pilha e cria uma pilha vazia. Repete até o usuário escolher retornar, chamando a função correspondente a
cada opção (empilhar, desempilhar, mostrar o topo e verificar se está vazia). Antes de desempilhar, verifica se a pilha está
vazia para não acessar um endereço inválido. Ao sair, libera toda a pilha.

Retorna 0 ao sair

*/
int menuPilha(){
    int menuSelecionado;
    int valor;
    NoPilha* minhaPilha = NULL;
    while (1){
        printf("\n===================================\n");
        printf("            PILHA (LIFO)           ");
        printf("\n===================================\n");
        printf("\nO que deseja fazer com a pilha?\n");
        printf("[1] - Empilhar\n[2] - Desempilhar\n");
        printf("[3] - Mostrar o topo\n[4] - Mostrar se está vazia\n[0] - Retornar\n");
        printf("\n------------------------------\nOpcao Selecionada: ");
        scanf("%d",  &menuSelecionado);
        printf("------------------------------\n");    
        switch(menuSelecionado){
            case 1:
                printf("\n\nQual valor deseja empilhar na lista?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");                    
                pilhaEmpilhar(&minhaPilha, valor);
                break;
            case 2:
                if(pilhaEstaVazia(&minhaPilha)){
                    printf("A pilha está vazia, nada a desempilhar.\n");
                } else{
                printf("O valor %d será removido da lista...\n", minhaPilha->valor);
                pilhaDesempilhar(&minhaPilha);
                }
                break;
            case 3: 
                pilhaMostrarTopo(&minhaPilha);
                break;
            case 4:
                if(pilhaEstaVazia(&minhaPilha)){
                    printf("A pilha está vazia.\n");
                } else{
                printf("A lista possui itens alocados!!");
                }    
                break;            
            case 0:
                printf("Retornando ao menu principal, sua pilha foi perdida...\n");
                liberarPilha(minhaPilha);
                return 0;
            default:
                printf("Opção inválida\n");
                break;
        }    
    }
}
/*
===================Função menuFila===================

Exibe o menu da fila e cria uma fila vazia, com início e fim NULL. Repete até o usuário escolher retornar, chamando a função
correspondente a cada opção (enfileirar, desenfileirar, mostrar a fila e verificar se está vazia). Ao sair, libera toda a fila.

Retorna 0 ao sair

*/
int menuFila(){
    int menuSelecionado;
    int valor;

    Fila minhaFila;
    minhaFila.inicio = NULL;
    minhaFila.fim = NULL;

    while(1){
        printf("\n===================================\n");
        printf("            FILA (FIFO)           ");
        printf("\n===================================\n");
        printf("\nO que deseja fazer com sua lista ligada?\n");
        printf("(1) - Enfileirar\n(2) - Desenfileirar\n");
        printf("(3) - Mostrar a fila\n(4) - Verificar se está vazia\n(0) - Retornar\n");
        printf("\n------------------------------\nOpcao Selecionada: ");
        scanf("%d",  &menuSelecionado);
        printf("------------------------------\n");
        
        switch(menuSelecionado){
            case 1:
                printf("\n\nQual valor deseja adicionar a fila?\n");
                printf("\n------------------------------\nValor inserido: ");
                scanf("%d", &valor);
                printf("------------------------------\n");    
                filaEnfileirar(&minhaFila, valor);
                break;

            case 2: 
                filaDesenfileirar(&minhaFila);
                break;
            case 3:
                filaMostrarTodos(&minhaFila);
                break;

            case 4: 
                if(FilaEstaVazia(&minhaFila)){
                    printf("A fila está vazia...");
                } else{
                    printf("A fila possui itens alocados!");
                }
                break;
                
            case 0:
                printf("Retornando ao menu principal, sua lista ligada foi perdida...\n");
                liberarFila(&minhaFila);
                return 0;
            
            default:
                printf("Opção inválida");
                break;
        }
    }    
} 

//int menuArvore(){} LEMBRAR DE RETORNAR AQUI DEPOIS!!!!!!!!


/*
===================Função menu===================

Exibe o menu principal e permite escolher com qual estrutura de dados trabalhar (lista ligada, pilha ou fila). Repete até
o usuário escolher sair.

Retorna 0 ao sair

*/
int menu(){

    while(1){
        printf("\n=======================================\n");
        printf("            MENU PRINCIPAL            ");
        printf("\n=======================================\n");
    int menuSelecionado;
    printf("Bem vindo!\nCom qual estrutura de dados deseja trabalhar?\n[1] - Lista Ligada\n");
    printf("[2] - Pilha\n[3] - Fila\n[4] - Árvore binária de busca(WIP!)\n[0] - Sair\n");
    printf("\n------------------------------\nOpcao Selecionada: ");
    scanf("%d",  &menuSelecionado);
    printf("------------------------------\n"); 

    switch(menuSelecionado){
        case 1:
            menuLista();
            break;
        case 2:
            menuPilha();
            break;
        case 3: 
            menuFila();
            break;
        case 4:
            printf("Função em desenvolvimento");
            break;
        case 0:
            return 0;
        default:
            printf("Opção inválida\n");
            return 0;
    }
} 
}

/*
===================Função main===================

Ponto de entrada do programa

*/
int main(){
    menu();

    return 0;
}