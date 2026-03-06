#pragma once

#include <string.h>

/**
 * @brief Constante pour le nombre maximum de joueurs
 */
enum { MAX_JOUEURS = 10, JOUEUR_INCONNU = -1 }; ///< Nombre maximum de joueurs dans une partie

/**
 * @brief Structure représentant un joueur.
 */
typedef struct {
    char* nom;          ///< Nom du joueur (alloué dynamiquement)
    int score;          ///< Score actuel du joueur
    int peut_jouer;     ///< Indique si le joueur peut jouer durant le tour courant (1) ou non (0)
} Joueur;

/**
 * @brief Crée un nouveau joueur avec le nom donné.
 * @param[in] nom Le nom du joueur.
 * @return L'adresse du joueur créé, ou NULL en cas d'échec d'allocation.
 */
Joueur* creer_joueur(const char* nom);

/**
 * @brief Libère la mémoire occupée par un joueur.
 * @param[in,out] joueur L'adresse du joueur à libérer.
 */
void liberer_joueur(Joueur* joueur);

/**
 * @brief Trie un tableau de joueurs par score décroissant, puis par ordre alphabétique en cas d'égalité.
 * @param[in,out] joueurs Le tableau des joueurs (pointeurs) à trier.
 * @param[in] nbJoueurs Le nombre de joueurs dans le tableau.
 */
void trier_joueurs_par_score(Joueur** joueurs, int nbJoueurs);

/**
 * @brief Recherche un joueur par son nom dans un tableau.
 * @param[in] joueurs Le tableau des joueurs (pointeurs).
 * @param[in] nbJoueurs Le nombre de joueurs dans le tableau.
 * @param[in] nom Le nom du joueur à rechercher.
 * @return L'indice du joueur dans le tableau, ou -1 si non trouvé.
 */
int trouver_joueur_par_nom(Joueur** joueurs, int nbJoueurs, const char* nom);

/**
* @brief Teste les fonctions spécifiques au tables du composant Joueur .
*/
void testJoueur();