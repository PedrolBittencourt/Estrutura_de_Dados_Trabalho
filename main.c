#include "leitura.h"
#include "matchlist.h"
#include "saida.h"
#include "resultados.h"
#include "teamlist.h"
#include <stdio.h>

#define TEAMS_FILE "times.csv"
#define MATCHES_FILE "partidas.csv"
#define RANKING_FILE "classificacao.csv"

int main(void) {
    // Etapa 1: Leitura dos arquivos de entrada
    TeamList *teams = leitura_times(TEAMS_FILE);

    if (teams == NULL)
        return 1;

    MatchList *matches = leitura_partidas(MATCHES_FILE, teams);

    if (matches == NULL) {
        tl_free(teams);
        return 1;
    }

    // Etapa 2: Percorrer partidas para coletar resultados de cada time.
    resultados_apurar(teams, matches);

    // Etapa 3: classificação com criação de nova lista ordenada sem algoritmo de ordenação.
    TeamList *ranking = resultados_classificar(teams);

    if (ranking == NULL) {
        fprintf(stderr, "Erro: sem memória para montar a classificação\n");
        ml_free(matches);
        tl_free(teams);
        return 1;
    }

    // Etapa 4: Mostrar tabela e resumo na tela, e a tabela também em classificacao.csv. 
    saida_imprimir_tabela(ranking);
    saida_imprimir_resumo(ranking, matches);

    int status = 0;

    if (!saida_gravar_csv(ranking, RANKING_FILE)) {
        fprintf(stderr, "Erro: não foi possível gravar %s\n", RANKING_FILE);
        status = 1;
    }

    //Etapa para evitar free duplo.
    tl_free_shallow(ranking);
    ml_free(matches);
    tl_free(teams);

    return status;
}
