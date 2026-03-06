#include "joueur.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#pragma warning(disable : 4996)

Joueur* creer_joueur(const char* nom) {
    if (!nom) return NULL;

    Joueur* joueur = malloc(sizeof(Joueur));
    if (!joueur) return NULL;

    joueur->nom = malloc(strlen(nom) + 1);
    if (!joueur->nom) {
        free(joueur);
        return NULL;
    }

    strcpy(joueur->nom, nom);
    joueur->score = 0;
    joueur->peut_jouer = 1;
    return joueur;
}

void liberer_joueur(Joueur* joueur) {
    if (!joueur) return;
    if (joueur->nom) free(joueur->nom);
    free(joueur);
}

static int comparer_joueurs(const void* a, const void* b) {
    const Joueur** ja = (const Joueur**)a;
    const Joueur** jb = (const Joueur**)b;

    if (!*ja || !*jb) return 0;

    if ((*jb)->score != (*ja)->score) {
        return (*jb)->score - (*ja)->score;
    }

    return strcmp((*ja)->nom, (*jb)->nom);
}

void trier_joueurs_par_score(Joueur** joueurs, int nbJoueurs) {
    if (!joueurs || nbJoueurs <= 1) return;

    qsort(joueurs, nbJoueurs, sizeof(Joueur*), comparer_joueurs);
}

int trouver_joueur_par_nom(Joueur** joueurs, int nbJoueurs, const char* nom) {
    if (!joueurs || !nom) return -1;

    for (int i = 0; i < nbJoueurs; i++) {
        if (joueurs[i] && strcmp(joueurs[i]->nom, nom) == 0) {
            return i;
        }
    }
    return JOUEUR_INCONNU;
}

void testJoueur() {
    Joueur* j1 = creer_joueur("Alice");
    Joueur* j2 = creer_joueur("Bob");
    Joueur* j3 = creer_joueur("Charlie");

    assert(j1 && j2 && j3);
    assert(strcmp(j1->nom, "Alice") == 0);
    assert(j1->score == 0);
    assert(j1->peut_jouer == 1);

    j1->score = 10;
    j2->score = 20;
    j3->score = 15;

    Joueur* joueurs[3] = { j1, j2, j3 };

    assert(trouver_joueur_par_nom(joueurs, 3, "Alice") == 0);
    assert(trouver_joueur_par_nom(joueurs, 3, "Bob") == 1);
    assert(trouver_joueur_par_nom(joueurs, 3, "David") == JOUEUR_INCONNU);

    trier_joueurs_par_score(joueurs, 3);
    assert(joueurs[0]->score == 20);
    assert(joueurs[1]->score == 15);
    assert(joueurs[2]->score == 10);

    j1->score = 10;
    j2->score = 10;
    j3->score = 10;

    trier_joueurs_par_score(joueurs, 3);
    assert(strcmp(joueurs[0]->nom, "Alice") == 0);
    assert(strcmp(joueurs[1]->nom, "Bob") == 0);
    assert(strcmp(joueurs[2]->nom, "Charlie") == 0);

    liberer_joueur(j1);
    liberer_joueur(j2);
    liberer_joueur(j3);

    printf("testJoueur OK\n");
}