#ifndef SAIDA_H
#define SAIDA_H

#include "matchlist.h"
#include "teamlist.h"

// Função para imprimir a tabela de times.
void saida_imprimir_tabela(TeamList *ranking);

// Função para imprimir o resumo e a classificação do campeonato.
void saida_imprimir_resumo(TeamList *ranking, MatchList *matches);

// Função para gravar o resumo e tabela em arquivo.csv
int saida_gravar_csv(TeamList *ranking, const char *path);

#endif
