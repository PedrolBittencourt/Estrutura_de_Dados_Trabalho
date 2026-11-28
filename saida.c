#include "saida.h"
#include <stdio.h>

#define NAME_WIDTH 17

// Função printf conta bytes, não letras seguindo o enunciado. Cada byte de continuação UTF-8 (formato 10xxxxxx) é descontado do tamanho.
// Um exemplo, o time "ESCorpiões", cujo "õ" do nome ocupa 2 bytes, recebe a quantidade certa de espaços e a coluna fica alinhada com os outros times.

static void imprimir_nome(const char *name) {
    int bytes = 0;
    int continuation = 0;

    for (const char *p = name; *p != '\0'; p++) {
        bytes++;
        if (((unsigned char)*p & 0xC0) == 0x80)
            continuation++;
    }

    int letters = bytes - continuation;
    printf("%s", name);

    for (int i = letters; i < NAME_WIDTH; i++)
        putchar(' ');
}

// A lista está na ordem da classificação, entao para o melhor ataque só se troca de time quando o novo tem mais gols marcados. Assim, em caso de empate, vale o time mais bem classificado. 

static Team *melhor_ataque(TeamList *ranking) {
    Team *best = tl_get(ranking, 0);

    for (int i = 1; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);

        if (team_goals_scored(t) > team_goals_scored(best))
            best = t;
    }

    return best;
}

// Função para melhor defesa que funciona igual a de melhor ataque, porém só vai trocar de time se o novo sofrer menos gols.
static Team *melhor_defesa(TeamList *ranking) {
    Team *best = tl_get(ranking, 0);

    for (int i = 1; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);

        if (team_goals_conceded(t) < team_goals_conceded(best))
            best = t;
    }

    return best;
}

void saida_imprimir_tabela(TeamList *ranking) {
    printf("%-5s%-5s%-*s%-5s%-5s%-5s%-5s%-5s%-5s%s\n",
           "Pos", "ID", NAME_WIDTH, "Time", "V", "E", "D", "GM", "GS", "S", "PG");

    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);

        // A posição é o índice na lista mais um; saldo e pontos são calculados na hora.
        printf("%-5d%-5d", i + 1, team_id(t));
        imprimir_nome(team_name(t));
        printf("%-5d%-5d%-5d%-5d%-5d%-5d%d\n",
               team_wins(t), team_draws(t), team_losses(t),
               team_goals_scored(t), team_goals_conceded(t),
               team_goal_difference(t), team_points(t));
    }
}

void saida_imprimir_resumo(TeamList *ranking, MatchList *matches) {
    // Total possui essa formula, pois em um turno de pontos corridos com n times, o total de partidas é a quantidade de times * (quantidade de times - 1) / 2. ex: 10 * (10-1)/2 = 45
    int teams = tl_size(ranking);
    int total = teams * (teams - 1) / 2;
    int played = ml_size(matches);

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total);

    if (played == 0) {
        printf("Nenhuma partida foi disputada: o campeonato ainda não começou.\n");
        return;
    }

    // O primeiro da lista ordenada é o líder pela classificação, mas só é campeão quando todas as partidas foram disputadas. 
    Team *first = tl_get(ranking, 0);
    printf("%s: %s (%d pontos)\n", played == total ? "Campeão" : "Líder",
           team_name(first), team_points(first));

    Team *attack = melhor_ataque(ranking);
    printf("Melhor ataque: %s (%d gols marcados)\n",
           team_name(attack), team_goals_scored(attack));

    Team *defense = melhor_defesa(ranking);
    printf("Melhor defesa: %s (%d gols sofridos)\n",
           team_name(defense), team_goals_conceded(defense));

    Match *biggest = ml_biggest_margin(matches);

    // Diferença zero para caso todas as partidas terminem empatadas
    if (match_goal_margin(biggest) == 0) {
        printf("Maior goleada: nenhuma (todas as partidas terminaram empatadas)\n");
        return;
    }

    // Cada partida guarda somente o id do time e resultados da partida, para pegar o nome vai ser preciso encontra na lista de classificação. 

    Team *team1 = tl_find_by_id(ranking, match_team1_id(biggest));
    Team *team2 = tl_find_by_id(ranking, match_team2_id(biggest));

    printf("Maior goleada: %s %d x %d %s\n",
           team_name(team1), match_goals_team1(biggest),
           match_goals_team2(biggest), team_name(team2));
}

int saida_gravar_csv(TeamList *ranking, const char *path) {
    FILE *f = fopen(path, "w");

    if (f == NULL)
        return 0;

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");

    // A saida da tabala de classificação é de uma linha por time com os campos separados por vírgula. 
    
    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);

        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1, team_id(t), team_name(t),
                team_wins(t), team_draws(t), team_losses(t),
                team_goals_scored(t), team_goals_conceded(t),
                team_goal_difference(t), team_points(t));
    }

    fclose(f);

    return 1;
}
