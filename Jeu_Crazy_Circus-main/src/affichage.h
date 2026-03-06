#pragma once

#include "config_partie.h"

/**
 * @brief Constantes pour l'affichage
 */
enum {
    NB_COLONNES = 4,              ///< Nombre de colonnes dans l'affichage (départ B/R, objectif B/R)
    MAX_ANIMAUX_PAR_PODIUM = 100, ///< Nombre maximum d'animaux par podium
    LARGEUR_MIN_BLEU = 4,         ///< Largeur minimale pour la colonne BLEU ("BLEU" = 4 caractères)
    LARGEUR_MIN_ROUGE = 5,        ///< Largeur minimale pour la colonne ROUGE ("ROUGE" = 5 caractères)
    NB_TIRETS = 4                 ///< Nombre de tirets pour la séparation ("----")
};

/**
 * @brief Type énuméré pour identifier les colonnes d'affichage
 */
typedef enum {
    COL_DEPART_BLEU = 0,    ///< Colonne du podium BLEU de départ
    COL_DEPART_ROUGE = 1,   ///< Colonne du podium ROUGE de départ
    COL_OBJECTIF_BLEU = 2,  ///< Colonne du podium BLEU objectif
    COL_OBJECTIF_ROUGE = 3  ///< Colonne du podium ROUGE objectif
} ColonneAffichage;

/**
 * @brief Affiche la situation de jeu en comparant la carte de départ et la carte objectif.
 * @param[in] depart La carte représentant l'état de départ.
 * @param[in] objectif La carte représentant l'état à atteindre.
 */
void afficher_situation(const Carte* depart, const Carte* objectif);

/**
 * @brief Affiche la liste des ordres autorisés pour la partie en cours.
 * @param[in] config La configuration de la partie contenant les ordres autorisés.
 */
void afficher_ordres_autorises(Config* config);

/**
 * @brief Affiche les scores des joueurs triés par ordre décroissant.
 * @param[in] joueurs Le tableau des joueurs (pointeurs vers Joueur).
 * @param[in] nbJoueurs Le nombre de joueurs dans le tableau.
 */
void afficher_scores(Joueur** joueurs, int nbJoueurs);