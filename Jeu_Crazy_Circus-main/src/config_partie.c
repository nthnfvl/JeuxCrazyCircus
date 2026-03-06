#include "config_partie.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#pragma warning (disable : 4996)

enum {
    DEBUT_ARGUMENTS = 1,
    MIN_JOUEURS = 2
};

void creer_partie(Partie* partie, int argc, const char* argv[]) {
    partie->joueurs = NULL;
    partie->nbJoueurs = 0;
    partie->carteDepart = NULL;
    partie->carteObjectif = NULL;

    if (argc - DEBUT_ARGUMENTS < MIN_JOUEURS) {
        printf("Erreur: au moins deux joueurs sont requis\n");
        return;
    }
    if (argc - DEBUT_ARGUMENTS > MAX_JOUEURS) {
        printf("Erreur: trop de joueurs (max %d)\n", MAX_JOUEURS);
        return;
    }

    partie->joueurs = malloc((argc - DEBUT_ARGUMENTS) * sizeof(Joueur*));
    if (!partie->joueurs) {
        printf("Erreur d'allocation memoire pour les joueurs\n");
        return;
    }

    if (!initVecteur(&partie->paquet.paquet, 1)) {
        printf("Erreur d'initialisation du paquet\n");
        free(partie->joueurs);
        partie->joueurs = NULL;
        return;
    }

    for (int i = 0; i < argc - DEBUT_ARGUMENTS; i++) {
        partie->joueurs[i] = NULL;
    }

    for (int i = DEBUT_ARGUMENTS; i < argc; i++) {
        for (int j = DEBUT_ARGUMENTS; j < i; j++) {
            if (strcmp(argv[i], argv[j]) == 0) {
                printf("Erreur: les noms des joueurs doivent etre distincts\n");
                liberer_joueurs_partie(partie);
                detruireVecteur(&partie->paquet.paquet);
                return;
            }
        }

        partie->joueurs[partie->nbJoueurs] = creer_joueur(argv[i]);
        if (!partie->joueurs[partie->nbJoueurs]) {
            printf("Erreur d'allocation memoire pour le joueur %s\n", argv[i]);
            liberer_joueurs_partie(partie);
            detruireVecteur(&partie->paquet.paquet);
            return;
        }
        partie->nbJoueurs++;
    }
}

void liberer_joueurs_partie(Partie* partie) {
    if (!partie) return;

    if (partie->joueurs) {
        for (int i = 0; i < partie->nbJoueurs; i++) {
            if (partie->joueurs[i]) {
                liberer_joueur(partie->joueurs[i]);
                partie->joueurs[i] = NULL;
            }
        }
        free(partie->joueurs);
        partie->joueurs = NULL;
    }
    partie->nbJoueurs = 0;
}

int init_partie(Partie* partie, Config* config) {
    detruireVecteur(&partie->paquet.paquet);

    if (!initPaquet(&partie->paquet, config->animaux, config->nb_animaux)) {
        if (!initVecteur(&partie->paquet.paquet, 1)) {
            return 0;
        }
        return 0;
    }

    partie->carteDepart = tirerCarte(&partie->paquet);
    partie->carteObjectif = tirerCarte(&partie->paquet);

    if (!partie->carteDepart || !partie->carteObjectif) {
        if (partie->carteDepart) {
            detruireCarte(partie->carteDepart);
            free(partie->carteDepart);
        }
        if (partie->carteObjectif) {
            detruireCarte(partie->carteObjectif);
            free(partie->carteObjectif);
        }
        detruirePaquet(&partie->paquet);
        return 0;
    }

    return 1;
}

void detruire_partie(Partie* partie) {
    if (!partie) return;

    if (partie->carteDepart) {
        detruireCarte(partie->carteDepart);
        free(partie->carteDepart);
        partie->carteDepart = NULL;
    }
    if (partie->carteObjectif) {
        detruireCarte(partie->carteObjectif);
        free(partie->carteObjectif);
        partie->carteObjectif = NULL;
    }
    detruireVecteur(&partie->paquet.paquet);

    liberer_joueurs_partie(partie);
}

void reinitialiser_droits_joueurs(Partie* partie) {
    if (!partie || !partie->joueurs) return;

    for (int i = 0; i < partie->nbJoueurs; i++) {
        if (partie->joueurs[i]) {
            partie->joueurs[i]->peut_jouer = 1;
        }
    }
}

void testPartie() {
    Partie partie;
    const char* argv[] = { "prog", "Alice", "Bob", "Charlie" };

    creer_partie(&partie, 4, argv);

    assert(partie.nbJoueurs == 3);
    assert(partie.joueurs != NULL);
    assert(partie.joueurs[0] != NULL);
    assert(partie.joueurs[1] != NULL);
    assert(partie.joueurs[2] != NULL);
    assert(strcmp(partie.joueurs[0]->nom, "Alice") == 0);
    assert(strcmp(partie.joueurs[1]->nom, "Bob") == 0);
    assert(strcmp(partie.joueurs[2]->nom, "Charlie") == 0);

    partie.joueurs[0]->peut_jouer = 0;
    partie.joueurs[1]->peut_jouer = 0;
    reinitialiser_droits_joueurs(&partie);
    assert(partie.joueurs[0]->peut_jouer == 1);
    assert(partie.joueurs[1]->peut_jouer == 1);
    assert(partie.joueurs[2]->peut_jouer == 1);

    detruire_partie(&partie);

    printf("testPartie OK\n");
}