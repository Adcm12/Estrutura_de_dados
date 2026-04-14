#include "estrutura.h"
#include <stdlib.h>

// Nó interno: atua como o "elo" que guarda a requisição e aponta para o próximo da fila
typedef struct No {
    Requisicao* requisicao;
    struct No* proximo;
} No;

// A estrutura de controle armazena o início, o fim e a contagem total de itens [cite: 11]
struct Estrutura {
    No* inicio;
    No* fim;
    int tamanho;
};

Estrutura* create() {
    // Aloca a "cabeça" da estrutura que controlará toda a fila
    Estrutura* est = (Estrutura*) malloc(sizeof(Estrutura));
    if (est != NULL) {
        est->inicio = NULL;
        est->fim = NULL;
        est->tamanho = 0;
    }
    return est;
}

void inserir(Estrutura* estrutura, Requisicao* requisicao) {
    if (estrutura == NULL || requisicao == NULL) return;

    // Cria um novo nó para encapsular a requisição do paciente
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return;

    novo->requisicao = requisicao;
    novo->proximo = NULL;

    // Lógica O(1): conectamos o novo nó diretamente através do ponteiro 'fim' [cite: 28]
    if (estrutura->inicio == NULL) {
        // Se a fila estiver vazia, o primeiro nó é tanto o início quanto o fim
        estrutura->inicio = novo;
    } else {
        // O atual último nó da fila passa a apontar para este novo nó
        estrutura->fim->proximo = novo;
    }
    
    // Atualizamos o controle da estrutura para que o 'fim' seja o novo nó inserido
    estrutura->fim = novo;
    estrutura->tamanho++;
}

Requisicao* remover(Estrutura* estrutura) {
    // Se a fila estiver vazia, não há o que remover [cite: 9, 10]
    if (estrutura == NULL || estrutura->inicio == NULL) return NULL;

    // Guardamos a referência do nó que está na frente (mais antigo)
    No* noRemovido = estrutura->inicio;
    Requisicao* reqRetornada = noRemovido->requisicao;

    // O início da fila passa a ser o segundo elemento (o próximo do que está saindo)
    estrutura->inicio = noRemovido->proximo;
    
    // Caso a fila tenha ficado vazia, limpamos também o ponteiro do fim
    if (estrutura->inicio == NULL) {
        estrutura->fim = NULL;
    }

    // Liberamos a memória do "Nó" (o envelope), mas preservamos a "Requisição" para o teste.c [cite: 29]
    free(noRemovido); 
    estrutura->tamanho--;

    return reqRetornada;
}

// Retorna o valor da variável contadora (evita percorrer a lista, garantindo O(1)) [cite: 11]
int get_size(Estrutura* estrutura) {
    return (estrutura != NULL) ? estrutura->tamanho : 0;
}

// Realiza a limpeza completa para evitar vazamento de memória (Memory Leaks) [cite: 44]
void libera_estrutura(Estrutura* estrutura) {
    if (estrutura != NULL) {
        No* atual = estrutura->inicio;
        while (atual != NULL) {
            No* proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
        // Por fim, liberamos a própria estrutura de controle
        free(estrutura);
    }
}