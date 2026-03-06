#pragma once
#include "vecteur.h"

/**
 * @brief Représente une carte avec deux podiums : BLEU et ROUGE
 */
typedef struct {
    Vecteur bleu;  ///< Pile du podium bleu
    Vecteur rouge; ///< Pile du podium rouge
} Carte;

/**
 * @brief Couleur d'un podium dans la carte
 */
typedef enum {
    CARTE_BLEU, ///< Podium bleu
    CARTE_ROUGE ///< Podium rouge
} CarteCouleur;

/**
 * @brief Initialise une carte avec une capacité donnée pour chaque podium.
 * @param[out] carte L'adresse de la carte à initialiser.
 * @param[in] capacite La capacité initiale des vecteurs bleu et rouge.
 * @return 1 en cas de succès, 0 en cas d'échec (manque de mémoire).
 */
int initCarte(Carte* carte, int capacite);

/**
 * @brief Libère la mémoire occupée par une carte.
 * @param[in,out] carte L'adresse de la carte à détruire.
 */
void detruireCarte(Carte* carte);

/**
 * @brief Retourne le nombre d'animaux présents sur un podium donné.
 * @param[in] carte L'adresse de la carte.
 * @param[in] couleur La couleur du podium (BLEU ou ROUGE).
 * @return Le nombre d'animaux sur le podium spécifié.
 */
int nbAnimaux(const Carte* carte, CarteCouleur couleur);

/**
 * @brief Retourne l'animal au sommet d'un podium donné.
 * @param[in] carte L'adresse de la carte.
 * @param[in] couleur La couleur du podium (BLEU ou ROUGE).
 * @return L'animal au sommet du podium, ou NULL si le podium est vide.
 */
ItemV sommet(const Carte* carte, CarteCouleur couleur);

/**
 * @brief Applique l'ordre KI (déplace un animal du podium BLEU vers ROUGE).
 * @param[in,out] carte L'adresse de la carte.
 * @return 1 si l'ordre a été appliqué, 0 sinon (podium bleu vide).
 */
int ordreKI(Carte* carte);

/**
 * @brief Applique l'ordre LO (déplace un animal du podium ROUGE vers BLEU).
 * @param[in,out] carte L'adresse de la carte.
 * @return 1 si l'ordre a été appliqué, 0 sinon (podium rouge vide).
 */
int ordreLO(Carte* carte);

/**
 * @brief Applique l'ordre SO (échange les animaux au sommet des deux podiums).
 * @param[in,out] carte L'adresse de la carte.
 * @return 1 si l'ordre a été appliqué, 0 sinon (un des podiums est vide).
 */
int ordreSO(Carte* carte);

/**
 * @brief Applique l'ordre NI (fait passer l'animal de la base au sommet du podium BLEU).
 * @param[in,out] carte L'adresse de la carte.
 * @return 1 si l'ordre a été appliqué, 0 sinon (podium bleu a moins de 2 animaux).
 */
int ordreNI(Carte* carte);

/**
 * @brief Applique l'ordre MA (fait passer l'animal de la base au sommet du podium ROUGE).
 * @param[in,out] carte L'adresse de la carte.
 * @return 1 si l'ordre a été appliqué, 0 sinon (podium rouge a moins de 2 animaux).
 */
int ordreMA(Carte* carte);

/**
 * @brief Applique un ordre à la carte en fonction de son code.
 * @param[in,out] carte L'adresse de la carte.
 * @param[in] ordre Le code de l'ordre ("KI", "LO", "SO", "NI", "MA").
 * @return 1 si l'ordre a été appliqué, 0 sinon (ordre inconnu ou impossible).
 */
int appliquerOrdre(Carte* carte, const char* ordre);

/**
* @brief Teste les fonctions spécifiques au tables du composant Carte .
*/
void testCarte();