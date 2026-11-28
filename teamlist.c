#include "teamlist.h"
#include <stdlib.h>

// Estrutura de uma lista duplamente encadeada.
struct node {
    Team *team;
    struct node *next;
    struct node *prev;
};

// Estrutura armazenando o primeiro e último elemento.
struct teamlist {
    struct node *first;
    struct node *last;
    int size;
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));

    if (tl == NULL)
        return NULL;

    tl->first = NULL;
    tl->last = NULL;
    tl->size = 0;

    return tl;
}

// Essa função vai encadeiar um nó já alocado no fim da lista
static void link_last(TeamList *tl, struct node *n) {
    n->next = NULL;
    n->prev = tl->last;

    if (tl->last == NULL)
        tl->first = n;
    else
        tl->last->next = n;

    tl->last = n;
    tl->size++;
}

int tl_append(TeamList *tl, Team *t) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL)
        return 0;

    n->team = t;
    link_last(tl, n);

    return 1;
}

int tl_insert_ranked(TeamList *tl, Team *t) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL)
        return 0;

    n->team = t;

    // Avança até o time que ainda não vai estar ordenado.
    struct node *cur = tl->first;

    while (cur != NULL && !team_ranks_before(t, cur->team))
        cur = cur->next;

    if (cur == NULL) {
        link_last(tl, n);
        return 1;
    }

    n->next = cur;
    n->prev = cur->prev;

    if (cur->prev == NULL)
        tl->first = n;
    else
        cur->prev->next = n;

    cur->prev = n;
    tl->size++;

    return 1;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    if (i < 0 || i >= tl->size)
        return NULL;

    struct node *cur;

    // A busca se inicia pela ponta mais próxima da posição que foi pedida.
    if (i < tl->size / 2) {
        cur = tl->first;
        for (int k = 0; k < i; k++)
            cur = cur->next;
    } else {
        cur = tl->last;
        for (int k = tl->size - 1; k > i; k--)
            cur = cur->prev;
    }

    return cur->team;
}

Team *tl_find_by_id(TeamList *tl, int id) {
    for (struct node *cur = tl->first; cur != NULL; cur = cur->next) {
        if (team_id(cur->team) == id)
            return cur->team;
    }

    return NULL;
}

// Aqui irá percorre a lista liberando os nós.
static void release(TeamList *tl, int free_teams) {
    if (tl == NULL)
        return;

    struct node *cur = tl->first;

    while (cur != NULL) {
        struct node *next = cur->next;

        if (free_teams)
            team_free(cur->team);

        free(cur);
        cur = next;
    }

    free(tl);
}

void tl_free(TeamList *tl) {
    release(tl, 1);
}

void tl_free_shallow(TeamList *tl) {
    release(tl, 0);
}
