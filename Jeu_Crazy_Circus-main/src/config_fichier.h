#pragma once

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Constantes pour la configuration
 */
enum {
    MAX_ANIMAUX = 10,   ///< Nombre maximum d'animaux dans une configuration
    MAX_ORDRES = 5,     ///< Nombre maximum d'ordres dans une configuration
    TAILLE_LIGNE = 256  ///< Taille maximale d'une ligne de configuration
};

/**
 * @brief Structure contenant la configuration du jeu.
 */
typedef struct {
    char** animaux;     ///< Tableau des noms d'animaux
    int nb_animaux;     ///< Nombre d'animaux dans le tableau
    char** ordres;      ///< Tableau des ordres autorisés
    int nb_ordres;      ///< Nombre d'ordres dans le tableau
} Config;

/**
 * @brief Lit et vérifie la configuration depuis le fichier "crazy.cfg".
 * @param[out] config L'adresse de la structure Config à remplir.
 * @return 1 si la configuration est valide, 0 sinon.
 */
int verif_config(Config* config);

/**
 * @brief Affiche la liste des ordres autorisés dans la configuration.
 * @param[in] config L'adresse de la configuration.
 */
void afficher_ordres(Config* config);

/**
 * @brief Libère la mémoire occupée par une configuration.
 * @param[in,out] config L'adresse de la configuration à libérer.
 */
void liberer_config(Config* config);