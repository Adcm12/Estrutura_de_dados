#include "requisicao.h"
#include <stdlib.h>
#include <string.h>

// Definição da estrutura com tamanhos fixos conforme especificado no PDF [cite: 6, 8]
struct Requisicao {
    char nome[40];
    int inscricao;
    char procedimento[10];
};

Requisicao* cria_requisicao(char* nome, int inscricao, char* procedimento) {
    // Alocação dinâmica para que os dados do paciente persistam na memória Heap [cite: 29, 44]
    Requisicao* req = (Requisicao*) malloc(sizeof(Requisicao));
    
    if (req != NULL) {
        // strncpy evita estouro de memória (buffer overflow) limitando a cópia ao tamanho do array
        strncpy(req->nome, nome, 39);
        req->nome[39] = '\0'; // Garante que a string sempre termine com o caractere nulo
        
        req->inscricao = inscricao;
        
        strncpy(req->procedimento, procedimento, 9);
        req->procedimento[9] = '\0';
    }
    return req;
}

// Libera o bloco de memória específico alocado para este paciente [cite: 29]
void libera(Requisicao* requisicao) {
    if (requisicao != NULL) {
        free(requisicao);
    }
}

// Funções de acesso (Getters) para permitir a leitura sem expor a struct diretamente [cite: 30]
char* get_nome(Requisicao* requisicao) {
    return (requisicao != NULL) ? requisicao->nome : NULL;
}

int get_inscricao(Requisicao* requisicao) {
    return (requisicao != NULL) ? requisicao->inscricao : 0;
}

char* get_procedimento(Requisicao* requisicao) {
    return (requisicao != NULL) ? requisicao->procedimento : NULL;
}