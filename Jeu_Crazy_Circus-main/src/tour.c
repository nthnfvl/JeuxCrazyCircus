
#include "tour.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#pragma warning (disable : 4996)

int est_ordre_autorise(const char* ordre, Config* config) {
    for (int i = 0; i < config->nb_ordres; i++) {
        if (strcmp(ordre, config->ordres[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int sequence_correcte(const Carte* depart, const Carte* objectif, char** seq, int nbOrdres) {
    Carte tmp;

    if (!initCarte(&tmp, CAPACITE_CARTE_TMP)) {
        return 0;
    }

    for (int i = 0; i < taille(&depart->bleu); i++) {
        if (!ajouter(&tmp.bleu, obtenir(&depart->bleu, i))) {
            detruireCarte(&tmp);
            return 0;
        }
    }
    for (int i = 0; i < taille(&depart->rouge); i++) {
        if (!ajouter(&tmp.rouge, obtenir(&depart->rouge, i))) {
            detruireCarte(&tmp);
            return 0;
        }
    }

    for (int i = 0; i < nbOrdres; i++) {
        if (!appliquerOrdre(&tmp, seq[i])) {
            detruireCarte(&tmp);
            return 0;
        }
    }

    int correct = 1;

    if (taille(&tmp.bleu) != taille(&objectif->bleu) ||
        taille(&tmp.rouge) != taille(&objectif->rouge)) {
        correct = 0;
    }
    else {
        for (int i = 0; i < taille(&tmp.bleu); i++) {
            if (strcmp((char*)obtenir(&tmp.bleu, i), (char*)obtenir(&objectif->bleu, i)) != 0) {
                correct = 0;
                break;
            }
        }
        if (correct) {
            for (int i = 0; i < taille(&tmp.rouge); i++) {
                if (strcmp((char*)obtenir(&tmp.rouge, i), (char*)obtenir(&objectif->rouge, i)) != 0) {
                    correct = 0;
                    break;
                }
            }
        }
    }

    detruireCarte(&tmp);
    return correct;
}

int jouer_tour(Partie* partie, Config* config) {
    char ligne[TAILLE_LIGNE_ENTREE];
    char joueurNom[TAILLE_NOM_JOUEUR] = { 0 };
    char sequence[TAILLE_SEQUENCE] = { 0 };
    int joueursRestants = partie->nbJoueurs;

    reinitialiser_droits_joueurs(partie);
    afficher_situation(partie->carteDepart, partie->carteObjectif);

    while (1) {
        if (!fgets(ligne, sizeof(ligne), stdin)) {
            return 0;
        }

        ligne[strcspn(ligne, "\n")] = 0;

        memset(joueurNom, 0, sizeof(joueurNom));
        memset(sequence, 0, sizeof(sequence));

        if (sscanf(ligne, "%63s %255s", joueurNom, sequence) != NOMBRE_CHAMPS_ATTENDUS) {
            printf("Format incorrect\n");
            continue;
        }

        int idx = trouver_joueur_par_nom(partie->joueurs, partie->nbJoueurs, joueurNom);

        if (idx == -1) {
            printf("Joueur inconnu\n");
            continue;
        }

        if (!partie->joueurs[idx]->peut_jouer) {
            printf("%s ne peut pas jouer\n", joueurNom);
            continue;
        }

        int len = strlen(sequence);
        if (len % 2 != 0) {
            printf("Sequence invalide\n");
            partie->joueurs[idx]->peut_jouer = 0;
            joueursRestants--;

            if (joueursRestants == 1) {
                for (int i = 0; i < partie->nbJoueurs; i++) {
                    if (partie->joueurs[i]->peut_jouer) {
                        printf("%s gagne un point car lui seul peut encore jouer durant ce tour\n",
                            partie->joueurs[i]->nom);
                        partie->joueurs[i]->score++;
                        break;
                    }
                }
                break;
            }
            continue;
        }

        int nbOrdres = len / 2;
        char** ordres = malloc(nbOrdres * sizeof(char*));
        if (!ordres) {
            printf("Erreur memoire\n");
            return 0;
        }

        int ordre_invalide = 0;
        char ordre_inconnu[TAILLE_ORDRE] = { 0 };

        for (int i = 0; i < nbOrdres; i++) {
            ordres[i] = malloc(TAILLE_ORDRE * sizeof(char));
            if (!ordres[i]) {
                for (int j = 0; j < i; j++) free(ordres[j]);
                free(ordres);
                printf("Erreur memoire\n");
                return 0;
            }
            ordres[i][0] = sequence[i * 2];
            ordres[i][1] = sequence[i * 2 + 1];
            ordres[i][2] = '\0';

            if (!est_ordre_autorise(ordres[i], config)) {
                ordre_invalide = 1;
                strcpy(ordre_inconnu, ordres[i]);
                for (int j = 0; j <= i; j++) free(ordres[j]);
                free(ordres);
                break;
            }
        }

        if (ordre_invalide) {
            printf("L'ordre %s n'existe pas\n", ordre_inconnu);
            partie->joueurs[idx]->peut_jouer = 0;
            joueursRestants--;

            if (joueursRestants == 1) {
                for (int i = 0; i < partie->nbJoueurs; i++) {
                    if (partie->joueurs[i]->peut_jouer) {
                        printf("%s gagne un point car lui seul peut encore jouer durant ce tour\n",
                            partie->joueurs[i]->nom);
                        partie->joueurs[i]->score++;
                        break;
                    }
                }
                break;
            }
            continue;
        }

        int correct = sequence_correcte(partie->carteDepart, partie->carteObjectif, ordres, nbOrdres);

        for (int i = 0; i < nbOrdres; i++) {
            free(ordres[i]);
        }
        free(ordres);

        if (correct) {
            printf("%s gagne un point\n", partie->joueurs[idx]->nom);
            partie->joueurs[idx]->score++;
            break;
        }
        else {
            printf("La sequence ne conduit pas a la situation attendue -- %s ne peut plus jouer durant ce tour\n",
                partie->joueurs[idx]->nom);
            partie->joueurs[idx]->peut_jouer = 0;
            joueursRestants--;

            if (joueursRestants == 1) {
                for (int i = 0; i < partie->nbJoueurs; i++) {
                    if (partie->joueurs[i]->peut_jouer) {
                        printf("%s gagne un point car lui seul peut encore jouer durant ce tour\n",
                            partie->joueurs[i]->nom);
                        partie->joueurs[i]->score++;
                        break;
                    }
                }
                break;
            }
        }
    }

    if (partie->carteDepart) {
        detruireCarte(partie->carteDepart);
        free(partie->carteDepart);
        partie->carteDepart = NULL;
    }

    partie->carteDepart = partie->carteObjectif;

    if (taille(&partie->paquet.paquet) > 0) {
        partie->carteObjectif = tirerCarte(&partie->paquet);
    }
    else {
        partie->carteObjectif = NULL;
    }
    printf("\n");
    return 1;
}

void testTour() {
    Config config;
    char* ordres[] = {"KI", "LO", "SO", "NI", "MA"};
    
    config.nb_ordres = 5;
    config.ordres = ordres;
    
    assert(est_ordre_autorise("KI", &config));
    assert(est_ordre_autorise("LO", &config));
    assert(est_ordre_autorise("SO", &config));
    assert(est_ordre_autorise("NI", &config));
    assert(est_ordre_autorise("MA", &config));
    assert(!est_ordre_autorise("XX", &config));
    assert(!est_ordre_autorise("", &config));
    
    Carte depart, objectif;
    assert(initCarte(&depart, 5));
    assert(initCarte(&objectif, 5));
    
    ajouter(&depart.bleu, "A");
    ajouter(&depart.rouge, "B");
    
    ajouter(&objectif.bleu, "A");
    ajouter(&objectif.rouge, "B");
    
    char** seqVide = NULL;
    assert(sequence_correcte(&depart, &objectif, seqVide, 0));
    
    detruireCarte(&depart);
    detruireCarte(&objectif);

    printf("testTour OK\n");
}