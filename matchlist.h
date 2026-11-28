#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"

// Estrutura para coletar as partidas, feita com lista encadeada.
typedef struct matchlist MatchList;

// Função para criar uma lista vazia.
MatchList *ml_create(void);

// Função que insere a partida no fim da lista. 
int ml_append(MatchList *ml, Match *m);

// Função que retorna a quantidade de partidas que a lista possui.
int ml_size(MatchList *ml);

// Função para retornar a partida na posição i 
Match *ml_get(MatchList *ml, int i);

// Função para encontrar a partida com a maior diferença de gols.
Match *ml_biggest_margin(MatchList *ml);

// Libera a lista e todas as partidas guardadas nela.
void ml_free(MatchList *ml);

#endif
