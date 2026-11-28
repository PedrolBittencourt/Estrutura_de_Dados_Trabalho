#include "match.h"
#include <stdlib.h>

struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals_team1;
    int goals_team2;
};

Match *match_create(int id, int team1_id, int team2_id, int goals_team1, int goals_team2) {
    Match *m = malloc(sizeof(Match));

    if (m == NULL)
        return NULL;

    m->id = id;
    m->team1_id = team1_id;
    m->team2_id = team2_id;
    m->goals_team1 = goals_team1;
    m->goals_team2 = goals_team2;

    return m;
}

int match_id(Match *m) {
    return m->id;
}

int match_team1_id(Match *m) {
    return m->team1_id;
}

int match_team2_id(Match *m) {
    return m->team2_id;
}

int match_goals_team1(Match *m) {
    return m->goals_team1;
}

int match_goals_team2(Match *m) {
    return m->goals_team2;
}

int match_goal_margin(Match *m) {
    if (m->goals_team1 > m->goals_team2)
        return m->goals_team1 - m->goals_team2;

    return m->goals_team2 - m->goals_team1;
}

void match_free(Match *m) {
    free(m);
}
