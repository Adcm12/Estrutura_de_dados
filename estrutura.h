#ifndef ESTRUTURA_H
#define ESTRUTURA_H

#include "requisicao.h"

// Ocultamento da estrutura interna da Fila
typedef struct Estrutura Estrutura;

// Funções da Fila
Estrutura* create();
void inserir(Estrutura* estrutura, Requisicao* requisicao);
Requisicao* remover(Estrutura* estrutura);
int get_size(Estrutura* estrutura);
void libera_estrutura(Estrutura* estrutura);

#endif