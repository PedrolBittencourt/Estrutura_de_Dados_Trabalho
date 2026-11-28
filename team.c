#include "team.h"
#include <stdlib.h>
#include <string.h>

// Conteúdo de cada time
struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(Team));

    if (t == NULL)
        return NULL;


    t->name = malloc(strlen(name) + 1);

    if (t->name == NULL) {
        free(t);
        return NULL;
    }

    strcpy(t->name, name);

    t->id = id;
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;

    return t;
}

int team_id(Team *t) {
    return t->id;
}

const char *team_name(Team *t) {
    return t->name;
}

int team_wins(Team *t) {
    return t->wins;
}

int team_draws(Team *t) {
    return t->draws;
}

int team_losses(Team *t) {
    return t->losses;
}

int team_goals_scored(Team *t) {
    return t->goals_scored;
}

int team_goals_conceded(Team *t) {
    return t->goals_conceded;
}

// Uso de novas funções para coletar pontos dos times

int team_goal_difference(Team *t) {
    return t->goals_scored - t->goals_conceded;
}

// Nova função para receber 3 pontos a cada e 1 ponto a cada empate. já derrota não pontua.

int team_points(Team *t) {
    return 3 * t->wins + t->draws;
}

void team_register_result(Team *t, int goals_scored, int goals_conceded) {
    // O resultado da partida é decidido comparando os gols marcados com os sofridos.
    if (goals_scored > goals_conceded)
        t->wins++;
    else if (goals_scored == goals_conceded)
        t->draws++;
    else
        t->losses++;

    t->goals_scored += goals_scored;
    t->goals_conceded += goals_conceded;
}

int team_ranks_before(Team *a, Team *b) {
    // Cada critério só é consultado se todos os anteriores empataram: PG, V, saldo, GM e, por fim, menor ID.
    if (team_points(a) != team_points(b))
        return team_points(a) > team_points(b);

    if (a->wins != b->wins)
        return a->wins > b->wins;

    if (team_goal_difference(a) != team_goal_difference(b))
        return team_goal_difference(a) > team_goal_difference(b);

    if (a->goals_scored != b->goals_scored)
        return a->goals_scored > b->goals_scored;

    // Como o ID é único, dois times diferentes nunca empatam neste último critério. !!!!
    return a->id < b->id;
}

void team_free(Team *t) {
    if (t != NULL) {
        free(t->name);
        free(t);
    }
}
