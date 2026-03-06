#pragma once

#include "config_partie.h"
#include "affichage.h"
/**
 * @brief Constantes pour le module tour
 */
enum {
    TAILLE_LIGNE_ENTREE = 256,      ///< Taille maximale d'une ligne d'entrée
    TAILLE_NOM_JOUEUR = 64,         ///< Taille maximale d'un nom de joueur
    TAILLE_SEQUENCE = 256,          ///< Taille maximale d'une séquence d'ordres
    TAILLE_ORDRE = 3,               ///< Taille d'un ordre (2 caractères + '\0')
    CAPACITE_CARTE_TMP = 10,        ///< Capacité initiale pour la carte temporaire
    NOMBRE_CHAMPS_ATTENDUS = 2,     ///< Nombre de champs attendus dans l'entrée
    NOMBRE_CARACTERES_ORDRE = 2     ///< Nombre de caractères par ordre
};

/**
 * @brief Exécute un tour de jeu complet.
 * @param[in,out] partie L'adresse de la partie en cours.
 * @param[in] config La configuration du jeu.
 * @return 1 si le tour s'est terminé normalement, 0 en cas d'erreur.
 */
int jouer_tour(Partie* partie, Config* config);

/**
 * @brief Vérifie si un ordre fait partie des ordres autorisés dans la configuration.
 * @param[in] ordre Le code de l'ordre à vérifier.
 * @param[in] config La configuration du jeu.
 * @return 1 si l'ordre est autorisé, 0 sinon.
 */
int est_ordre_autorise(const char* ordre, Config* config);

/**
 * @brief Vérifie si une séquence d'ordres transforme la carte de départ en carte objectif.
 * @param[in] depart La carte de départ.
 * @param[in] objectif La carte objectif.
 * @param[in] seq Tableau des codes d'ordres.
 * @param[in] nbOrdres Nombre d'ordres dans la séquence.
 * @return 1 si la séquence est correcte, 0 sinon.
 */
int sequence_correcte(const Carte* depart, const Carte* objectif, char** seq, int nbOrdres);

/**
* @brief Teste les fonctions spécifiques au tables du composant Tour .
*/
void testTour();