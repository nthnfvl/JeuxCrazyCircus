#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config_fichier.h"

#pragma warning(disable: 4996)

static const char* ORDRES_CONNUS[] = { "KI", "LO", "SO", "NI", "MA" };
static const int NB_ORDERS_CONNUS = 5;

int verif_config(Config* config) {
    config->animaux = NULL;
    config->ordres = NULL;
    config->nb_animaux = 0;
    config->nb_ordres = 0;

    FILE* fichier = fopen("crazy.cfg", "r");
    if (fichier == NULL) {
        printf("Erreur: impossible d'ouvrir le fichier de configuration\n");
        return 0;
    }

    config->animaux = malloc(MAX_ANIMAUX * sizeof(char*));
    config->ordres = malloc(MAX_ORDRES * sizeof(char*));

    if (config->animaux == NULL || config->ordres == NULL) {
        printf("Erreur d'allocation mémoire\n");
        fclose(fichier);
        return 0;
    }

    for (int i = 0; i < MAX_ANIMAUX; i++) {
        config->animaux[i] = NULL;
    }
    for (int i = 0; i < MAX_ORDRES; i++) {
        config->ordres[i] = NULL;
    }

    char ligne[TAILLE_LIGNE];
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        printf("Erreur: impossible de lire les animaux\n");
        fclose(fichier);
        return 0;
    }

    char* mot = strtok(ligne, " \n");
    while (mot != NULL && config->nb_animaux < MAX_ANIMAUX) {
        config->animaux[config->nb_animaux] = malloc(strlen(mot) + 1);
        if (config->animaux[config->nb_animaux] == NULL) {
            printf("Erreur d'allocation mémoire pour un animal\n");
            fclose(fichier);
            return 0;
        }
        strcpy(config->animaux[config->nb_animaux], mot);
        config->nb_animaux++;
        mot = strtok(NULL, " \n");
    }

    if (config->nb_animaux < 2) {
        printf("Erreur: au moins deux animaux sont requis\n");
        fclose(fichier);
        return 0;
    }

    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        printf("Erreur: impossible de lire les ordres\n");
        fclose(fichier);
        return 0;
    }

    mot = strtok(ligne, " \n");
    while (mot != NULL && config->nb_ordres < MAX_ORDRES) {
        config->ordres[config->nb_ordres] = malloc(strlen(mot) + 1);
        if (config->ordres[config->nb_ordres] == NULL) {
            printf("Erreur d'allocation mémoire pour un ordre\n");
            fclose(fichier);
            return 0;
        }
        strcpy(config->ordres[config->nb_ordres], mot);
        config->nb_ordres++;
        mot = strtok(NULL, " \n");
    }

    fclose(fichier);

    if (config->nb_ordres < 3) {
        printf("Erreur: au moins trois ordres sont requis\n");
        return 0;
    }

    for (int i = 0; i < config->nb_ordres; i++) {
        int valide = 0;
        for (int j = 0; j < NB_ORDERS_CONNUS; j++) {
            if (strcmp(config->ordres[i], ORDRES_CONNUS[j]) == 0) {
                valide = 1;
                break;
            }
        }

        if (!valide) {
            printf("Erreur: ordre '%s' non reconnu\n", config->ordres[i]);
            return 0;
        }
    }

    return 1;
}

void afficher_ordres(Config* config) {
    for (int i = 0; i < config->nb_ordres; i++) {
        printf("%s", config->ordres[i]);
        if (i != config->nb_ordres - 1) printf(" | ");
    }
    printf("\n");
}

void liberer_config(Config* config) {
    for (int i = 0; i < config->nb_animaux; i++) {
        free(config->animaux[i]);
    }
    free(config->animaux);

    for (int i = 0; i < config->nb_ordres; i++) {
        free(config->ordres[i]);
    }
    free(config->ordres);
    config->animaux = NULL;
    config->ordres = NULL;
    config->nb_animaux = 0;
    config->nb_ordres = 0;
}