#ifndef RESULTADOS_H
#define RESULTADOS_H

#include "matchlist.h"
#include "teamlist.h"

// Função para percorrer as partidas e atualizar os times com os resultados das partidas.
void resultados_apurar(TeamList *teams, MatchList *matches);

// Função que retorna uma nova lista ordenada com ostimes ainda pertencendo à lista original. 
TeamList *resultados_classificar(TeamList *teams);

#endif
