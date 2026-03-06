#pragma once

#include "paquet.h"
#include "joueur.h"

/**
 * @brief Structure représentant une partie complète.
 */
typedef struct {
    Joueur** joueurs;       ///< Tableau de pointeurs vers les joueurs
    int nbJoueurs;          ///< Nombre de joueurs
    Carte* carteDepart;     ///< Carte de départ du tour courant
    Carte* carteObjectif;   ///< Carte objectif du tour courant
    Paquet paquet;          ///< Paquet de cartes
} Partie;

/**
 * @brief Crée une partie à partir des arguments de ligne de commande.
 * @param[out] partie L'adresse de la partie à initialiser.
 * @param[in] argc Nombre d'arguments.
 * @param[in] argv Tableau des arguments (premier argument est le nom du programme).
 * @note Le programme s'arrête en cas d'erreur (trop de joueurs, doublons, allocation).
 */
void creer_partie(Partie* partie, int argc, const char* argv[]);

/**
 * @brief Initialise la partie avec la configuration donnée.
 * @param[out] partie L'adresse de la partie à initialiser.
 * @param[in] config La configuration du jeu.
 * @return 1 en cas de succès, 0 en cas d'échec.
 */
int init_partie(Partie* partie, Config* config);

/**
 * @brief Détruit une partie et libère toute sa mémoire.
 * @param[in,out] partie L'adresse de la partie à détruire.
 */
void detruire_partie(Partie* partie);

/**
 * @brief Libère la mémoire occupée par les joueurs d'une partie.
 * @param[in,out] partie L'adresse de la partie.
 */
void liberer_joueurs_partie(Partie* partie);

/**
 * @brief Réinitialise les droits de jeu de tous les joueurs (peut_jouer = 1).
 * @param[in,out] partie L'adresse de la partie.
 */
void reinitialiser_droits_joueurs(Partie* partie);

/**
* @brief Teste les fonctions spécifiques au tables du composant Partie .
*/
void testPartie();