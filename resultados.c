#include "resultados.h"
#include <stddef.h>

void resultados_apurar(TeamList *teams, MatchList *matches) {
    for (int i = 0; i < ml_size(matches); i++) {
        Match *m = ml_get(matches, i);

        // A partida guarda só os ids, então os times são localizados na lista pelo id.
        Team *team1 = tl_find_by_id(teams, match_team1_id(m));
        Team *team2 = tl_find_by_id(teams, match_team2_id(m));

        if (team1 == NULL || team2 == NULL)
            continue;

        // Cada time recebe o resultado obtido na partida pelo seu próprio ponto de vista, desse jeito se um time marca gol, o outro consequentemente sofre gol.
        team_register_result(team1, match_goals_team1(m), match_goals_team2(m));
        team_register_result(team2, match_goals_team2(m), match_goals_team1(m));
    }
}

TeamList *resultados_classificar(TeamList *teams) {
    TeamList *ranking = tl_create();

    if (ranking == NULL)
        return NULL;

    // Time que forem sendo apurados já são adicionados à nova lista de forma ordenada.
    for (int i = 0; i < tl_size(teams); i++) {
        if (!tl_insert_ranked(ranking, tl_get(teams, i))) {

            tl_free_shallow(ranking);
            return NULL;
        }
    }

    return ranking;
}
