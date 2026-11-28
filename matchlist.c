#include "matchlist.h"
#include <stdlib.h>

// Nó da lista simplesmente encadeada que vai guardar somente a partida e o ponteiro para o próximo nó. 
struct node {
    Match *match;
    struct node *next;
};

// O ponteiro para o último nó permite inserir no fim sem percorrer a lista pelo next.
struct matchlist {
    struct node *first;
    struct node *last;
    int size;
};

MatchList *ml_create(void) {
    MatchList *ml = malloc(sizeof(MatchList));

    if (ml == NULL)
        return NULL;

    ml->first = NULL;
    ml->last = NULL;
    ml->size = 0;

    return ml;
}

int ml_append(MatchList *ml, Match *m) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL)
        return 0;

    n->match = m;
    n->next = NULL;

    if (ml->last == NULL)
        ml->first = n;
    else
        ml->last->next = n;

    ml->last = n;
    ml->size++;

    return 1;
}

int ml_size(MatchList *ml) {
    return ml->size;
}

Match *ml_get(MatchList *ml, int i) {
    if (i < 0 || i >= ml->size)
        return NULL;

    struct node *cur = ml->first;

    for (int k = 0; k < i; k++)
        cur = cur->next;

    return cur->match;
}

Match *ml_biggest_margin(MatchList *ml) {
    if (ml->first == NULL)
        return NULL;

    Match *biggest = ml->first->match;

    for (struct node *cur = ml->first->next; cur != NULL; cur = cur->next) {
        if (match_goal_margin(cur->match) > match_goal_margin(biggest))
            biggest = cur->match;
    }

    return biggest;
}

void ml_free(MatchList *ml) {
    if (ml == NULL)
        return;

    struct node *cur = ml->first;

    while (cur != NULL) {
        // O próximo nó é guardado antes do free, porque depois dele o nó atual não pode mais ser lido.
        struct node *next = cur->next;
        match_free(cur->match);
        free(cur);
        cur = next;
    }

    free(ml);
}
