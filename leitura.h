#ifndef LEITURA_H
#define LEITURA_H

#include "matchlist.h"
#include "teamlist.h"

// Arquivo modularizado para fazer a leitura do arquivo.csv de times pulando o cabeçalho
TeamList *leitura_times(const char *path);

// Arquivo modularizado para fazer a leitura do arquivo.csv de partidas ignorando o cabeçalho e devolvendo a lista com as partidas inválidas descartadas.
MatchList *leitura_partidas(const char *path, TeamList *teams);

#endif
