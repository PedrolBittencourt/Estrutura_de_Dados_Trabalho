#ifndef TEAM_H
#define TEAM_H

// TAD para armazenar informações e estatísticas de um time
typedef struct team Team;

// Função para alocar o time, que copia o nome e zera as estatísticas. 
Team *team_create(int id, const char *name);

// Declarações de funções
int team_id(Team *t);
const char *team_name(Team *t);
int team_wins(Team *t);
int team_draws(Team *t);
int team_losses(Team *t);
int team_goals_scored(Team *t);
int team_goals_conceded(Team *t);

// Funções para saldo de gols e coleta de pontos por resultado de partida
int team_goal_difference(Team *t);
int team_points(Team *t);

// Função para registrar o resultado de um time
void team_register_result(Team *t, int goals_scored, int goals_conceded);

// Devolve 1 se o time a deve ficar antes do time b na classificação, e 0 caso contrário.
int team_ranks_before(Team *a, Team *b);

// Libera o nome e o próprio time.
void team_free(Team *t);

#endif
