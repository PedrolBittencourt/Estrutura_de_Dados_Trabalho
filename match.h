#ifndef MATCH_H
#define MATCH_H

// Estrutura para uma única partida
typedef struct match Match;

// Aloca memória para a partida com os dados informados no resultado dela
Match *match_create(int id, int team1_id, int team2_id, int goals_team1, int goals_team2);

// funções que retornam o resultado de cada campo 
int match_id(Match *m);
int match_team1_id(Match *m);
int match_team2_id(Match *m);
int match_goals_team1(Match *m);
int match_goals_team2(Match *m);

// Função para encontrar a maior diferença de gols
int match_goal_margin(Match *m);

// Libera o espaço de memória alocado para a partida
void match_free(Match *m);

#endif
