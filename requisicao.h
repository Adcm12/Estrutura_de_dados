#ifndef REQUISICAO_H
#define REQUISICAO_H

// Ocultamento da estrutura interna
typedef struct Requisicao Requisicao;

// Construtor e Destrutor
Requisicao* cria_requisicao(char* nome, int inscricao, char* procedimento);
void libera(Requisicao* requisicao);

// Getters para acessar os dados (necessários para a função imprime do teste.c)
char* get_nome(Requisicao* requisicao);
int get_inscricao(Requisicao* requisicao);
char* get_procedimento(Requisicao* requisicao);

#endif