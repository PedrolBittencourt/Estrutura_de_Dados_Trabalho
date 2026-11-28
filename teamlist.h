#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

// Estrutura para armazenar de forma ordenada os times, implementada com lista duplamente encadeada.
typedef struct teamlist TeamList;

// Função para criar lista vazia para os times.
TeamList *tl_create(void);

// Função para adicionar um novo time ao final da lista de times.
int tl_append(TeamList *tl, Team *t);

// Função para adicionar um novo time na lista de maneira já ordenada.
int tl_insert_ranked(TeamList *tl, Team *t);

// Função que irá retornar a quantidade de times na lista.
int tl_size(TeamList *tl);

// Função para pegar um time que está na posição i.
Team *tl_get(TeamList *tl, int i);

// Função para procurar um time pelo seu id.
Team *tl_find_by_id(TeamList *tl, int id);

// Função Libera a lista e todos os times guardados nela. 
void tl_free(TeamList *tl);

// Libera só a lista e seus nós.
void tl_free_shallow(TeamList *tl);

#endif
