#include "affichage.h"
#include <stdio.h>
#include <string.h>

void afficher_situation(const Carte* depart, const Carte* objectif) {
    if (!depart || !objectif) return;

    int hauteurs[NB_COLONNES];
    hauteurs[COL_DEPART_BLEU] = taille(&depart->bleu);
    hauteurs[COL_DEPART_ROUGE] = taille(&depart->rouge);
    hauteurs[COL_OBJECTIF_BLEU] = taille(&objectif->bleu);
    hauteurs[COL_OBJECTIF_ROUGE] = taille(&objectif->rouge);

    int hauteur_max = 0;
    for (int i = 0; i < NB_COLONNES; i++) {
        if (hauteurs[i] > hauteur_max) {
            hauteur_max = hauteurs[i];
        }
    }

    const char* animaux[NB_COLONNES][MAX_ANIMAUX_PAR_PODIUM];
    for (int col = 0; col < NB_COLONNES; col++) {
        for (int ligne = 0; ligne < MAX_ANIMAUX_PAR_PODIUM; ligne++) {
            animaux[col][ligne] = NULL;
        }
    }

    for (int col = 0; col < NB_COLONNES; col++) {
        for (int ligne = 0; ligne < hauteurs[col]; ligne++) {
            if (col == COL_DEPART_BLEU) {
                animaux[col][ligne] = (char*)obtenir(&depart->bleu, ligne);
            }
            else if (col == COL_DEPART_ROUGE) {
                animaux[col][ligne] = (char*)obtenir(&depart->rouge, ligne);
            }
            else if (col == COL_OBJECTIF_BLEU) {
                animaux[col][ligne] = (char*)obtenir(&objectif->bleu, ligne);
            }
            else if (col == COL_OBJECTIF_ROUGE) {
                animaux[col][ligne] = (char*)obtenir(&objectif->rouge, ligne);
            }
        }
    }

    int largeurs[NB_COLONNES] = { LARGEUR_MIN_BLEU, LARGEUR_MIN_ROUGE, LARGEUR_MIN_BLEU, LARGEUR_MIN_ROUGE };

    for (int col = 0; col < NB_COLONNES; col++) {
        for (int ligne = 0; ligne < hauteurs[col]; ligne++) {
            if (animaux[col][ligne] != NULL) {
                int len = strlen(animaux[col][ligne]);
                if (len > largeurs[col]) {
                    largeurs[col] = len;
                }
            }
        }
    }

    for (int ligne_affichage = 0; ligne_affichage < hauteur_max; ligne_affichage++) {
        for (int col = 0; col < NB_COLONNES; col++) {
            const char* animal = NULL;

            int h = hauteurs[col];
            int ligne_vide = hauteur_max - h;

            if (ligne_affichage >= ligne_vide) {
                int idx_donnees = h - 1 - (ligne_affichage - ligne_vide);
                animal = animaux[col][idx_donnees];
            }

            printf("%-*s", largeurs[col], animal ? animal : "");

            if (col == COL_DEPART_BLEU) {
                printf("  ");
            }
            else if (col == COL_DEPART_ROUGE) {
                printf("       ");
            }
            else if (col == COL_OBJECTIF_BLEU) {
                printf("  ");
            }
        }
        printf("\n");
    }

    for (int col = 0; col < NB_COLONNES; col++) {
        printf("%-*s", largeurs[col], "----");

        if (col == COL_DEPART_BLEU) {
            printf("  ");
        }
        else if (col == COL_DEPART_ROUGE) {
            printf("  ==>  ");
        }
        else if (col == COL_OBJECTIF_BLEU) {
            printf("  ");
        }
    }
    printf("\n");

    const char* noms[NB_COLONNES] = { "BLEU", "ROUGE", "BLEU", "ROUGE" };
    for (int col = 0; col < NB_COLONNES; col++) {
        printf("%-*s", largeurs[col], noms[col]);

        if (col == COL_DEPART_BLEU) {
            printf("  ");
        }
        else if (col == COL_DEPART_ROUGE) {
            printf("       ");
        }
        else if (col == COL_OBJECTIF_BLEU) {
            printf("  ");
        }
    }
    printf("\n\n");
}

void afficher_ordres_autorises(Config* config) {
    int premier = 1;
    for (int i = 0; i < config->nb_ordres; i++) {
        if (!premier) printf(" | ");
        premier = 0;

        if (strcmp(config->ordres[i], "KI") == 0) printf("KI (B -> R)");
        else if (strcmp(config->ordres[i], "LO") == 0) printf("LO (B <- R)");
        else if (strcmp(config->ordres[i], "SO") == 0) printf("SO (B <-> R)");
        else if (strcmp(config->ordres[i], "NI") == 0) printf("NI (B ~)");
        else if (strcmp(config->ordres[i], "MA") == 0) printf("MA (R ~)");
    }
    printf("\n\n");
}

void afficher_scores(Joueur** joueurs, int nbJoueurs) {
    if (nbJoueurs == 0 || !joueurs) return;

    Joueur** classement = malloc(nbJoueurs * sizeof(Joueur*));
    if (!classement) return;

    for (int i = 0; i < nbJoueurs; i++) {
        classement[i] = joueurs[i];
    }

    for (int i = 0; i < nbJoueurs - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < nbJoueurs; j++) {
            if (classement[j]->score > classement[max_idx]->score) {
                max_idx = j;
            }
            else if (classement[j]->score == classement[max_idx]->score) {
                if (strcmp(classement[j]->nom, classement[max_idx]->nom) < 0) {
                    max_idx = j;
                }
            }
        }

        if (max_idx != i) {
            Joueur* temp = classement[i];
            classement[i] = classement[max_idx];
            classement[max_idx] = temp;
        }
    }

    for (int i = 0; i < nbJoueurs; i++) {
        printf("%s %d\n", classement[i]->nom, classement[i]->score);
    }

    free(classement);
}