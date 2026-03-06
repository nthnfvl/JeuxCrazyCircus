#pragma once
#include "carte.h"
#include "config_fichier.h"
#include "vecteur.h"

/**
 * @brief Structure représentant un paquet de cartes.
 */
typedef struct {
    Vecteur paquet;
} Paquet;

/**
 * @brief Initialise un paquet en générant toutes les cartes possibles à partir des animaux donnés.
 * @param[out] paquet L'adresse du paquet à initialiser.
 * @param[in] animaux Tableau des noms d'animaux.
 * @param[in] nb_animaux Nombre d'animaux dans le tableau.
 * @return 1 en cas de succès, 0 en cas d'échec (manque de mémoire).
 */
int initPaquet(Paquet* paquet, char** animaux, int nb_animaux);

/**
 * @brief Tire une carte aléatoire du paquet et la retire du paquet.
 * @param[in,out] paquet L'adresse du paquet.
 * @return L'adresse de la carte tirée, ou NULL si le paquet est vide.
 */
Carte* tirerCarte(Paquet* paquet);

/**
 * @brief Détruit un paquet et toutes les cartes qu'il contient.
 * @param[in,out] paquet L'adresse du paquet à détruire.
 */
void detruirePaquet(Paquet* paquet);

/**
 * @brief Crée une carte à partir d'une permutation d'animaux.
 * @param[in] permutation Tableau d'animaux avec un séparateur NULL.
 * @param[in] taille Taille du tableau de permutation.
 * @return L'adresse de la carte créée, ou NULL en cas d'échec.
 */
Carte* creerCarteDepuisPermutation(ItemV* permutation, int taille);

/**
 * @brief Génère toutes les permutations possibles d'un tableau et les ajoute au paquet.
 * @param[in,out] tableau Tableau d'animaux à permuter.
 * @param[in] taille Taille du tableau.
 * @param[in,out] paquet Paquet dans lequel ajouter les cartes générées.
 */
void genererPermutations(ItemV* tableau, int taille, Paquet* paquet);

/**
 * @brief Fonction de débogage affichant toutes les cartes du paquet.
 * @param[in] paquet Le paquet à afficher.
 */
void afficher_toutes_les_cartes_complet(const Paquet* paquet);

/**
* @brief Teste les fonctions spécifiques au tables du composant Paquet .
*/
void testPaquet();