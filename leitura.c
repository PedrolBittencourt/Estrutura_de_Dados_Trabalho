#include "leitura.h"
#include <stdio.h>

#define LINE_SIZE 256

// Função que cria o time e o insere na lista.
static int adicionar_time(TeamList *teams, int id, const char *name) {
    Team *t = team_create(id, name);

    if (t == NULL)
        return 0;

    if (!tl_append(teams, t)) {
        team_free(t);
        return 0;
    }

    return 1;
}

// Função para criar e adicionar a partida na lista.
static int adicionar_partida(MatchList *matches, int id, int team1_id, int team2_id,
                     int goals_team1, int goals_team2) {
    Match *m = match_create(id, team1_id, team2_id, goals_team1, goals_team2);

    if (m == NULL)
        return 0;

    if (!ml_append(matches, m)) {
        match_free(m);
        return 0;
    }

    return 1;
}

TeamList *leitura_times(const char *path) {
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir %s\n", path);
        return NULL;
    }

    TeamList *teams = tl_create();

    if (teams == NULL) {
        fprintf(stderr, "Erro: sem memória para criar a lista de times\n");
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    int ok = 1;


    if (fgets(line, sizeof(line), f) != NULL) {
        while (ok && fgets(line, sizeof(line), f) != NULL) {
            int id;
            char name[LINE_SIZE];

            // O nome vai até o fim da linha e as linhas em branco ou malformadas são puladas.
            if (sscanf(line, "%d,%255[^\r\n]", &id, name) != 2)
                continue;

            // O ID identifica o time de forma única, então uma repetição é ignorada com aviso.
            if (tl_find_by_id(teams, id) != NULL) {
                fprintf(stderr, "Aviso: time com ID %d repetido em %s foi ignorado\n", id, path);
                continue;
            }

            ok = adicionar_time(teams, id, name);
        }
    }

    fclose(f);

    if (!ok) {
        fprintf(stderr, "Erro: sem memória para carregar os times\n");
        tl_free(teams);
        return NULL;
    }

    return teams;
}

MatchList *leitura_partidas(const char *path, TeamList *teams) {
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir %s\n", path);
        return NULL;
    }

    MatchList *matches = ml_create();

    if (matches == NULL) {
        fprintf(stderr, "Erro: sem memória para criar a lista de partidas\n");
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    int ok = 1;

    // A primeira linha é o cabeçalho então é lida e descartada antes.
    if (fgets(line, sizeof(line), f) != NULL) {
        while (ok && fgets(line, sizeof(line), f) != NULL) {
            int id, team1_id, team2_id, goals1, goals2;

            // A linha precisa ter exatamente os cinco campos.
            if (sscanf(line, "%d,%d,%d,%d,%d", &id, &team1_id, &team2_id, &goals1, &goals2) != 5)
                continue;

            if (goals1 < 0 || goals2 < 0 || team1_id == team2_id ||
                tl_find_by_id(teams, team1_id) == NULL ||
                tl_find_by_id(teams, team2_id) == NULL) {
                fprintf(stderr, "Aviso: partida %d de %s é inválida e foi ignorada\n", id, path);
                continue;
            }

            ok = adicionar_partida(matches, id, team1_id, team2_id, goals1, goals2);
        }
    }

    fclose(f);

    if (!ok) {
        fprintf(stderr, "Erro: sem memória para carregar as partidas\n");
        ml_free(matches);
        return NULL;
    }

    return matches;
}
