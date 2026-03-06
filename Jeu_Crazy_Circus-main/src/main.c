#include "tour.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Programme principal du jeu Crazy Circus
 *
 * Ce jeu consiste à transformer une configuration d'animaux (carte de départ)
 * en une configuration cible (carte objectif) en utilisant une séquence d'ordres.
 *
 * Utilisation: ./crazy [joueur1] [joueur2] ... [joueurN]
 * Si aucun joueur n'est spécifié, utilise "Noel" et "Victor" par défaut
 *
 * Le jeu se déroule en tours successifs jusqu'à épuisement des cartes.
 * À chaque tour, les joueurs proposent des séquences d'ordres.
 * Le premier joueur à trouver la bonne séquence gagne un point.
 * Les autres joueurs peuvent être éliminés du tour s'ils font une erreur.
 *
 * La configuration du jeu est lue depuis le fichier "crazy.cfg"
 */
int main(int argc, const char* argv[]) {
    // Étape 1 : Chargement de la configuration
    Config config;
    if (!verif_config(&config)) {
        printf("Erreur de configuration\n");
        return 1;
    }

    // Étape 2 : Création de la partie
    Partie partie;
    creer_partie(&partie, argc, argv);

    // Étape 3 : Initialisation de la partie
    if (!init_partie(&partie, &config)) {
        printf("Impossible d'initialiser la partie\n");
        // Correction: libérer d'abord la configuration, puis la partie
        liberer_config(&config);
        detruire_partie(&partie);
        return 1;
    }

    // Afficher les ordres autorisés pour ce jeu
    afficher_ordres_autorises(&config);

    // Étape 4 : Boucle principale de jeu
    // Continue tant qu'il reste des cartes objectif à atteindre
    while (partie.carteObjectif != NULL) {
        if (!jouer_tour(&partie, &config)) {
            printf("Erreur pendant le tour de jeu\n");
            break;
        }
    }

    // Étape 5 : Affichage des scores finaux
    afficher_scores(partie.joueurs, partie.nbJoueurs);

    // Étape 6 : Nettoyage de la mémoire
    detruire_partie(&partie);
    liberer_config(&config);

    return 0;
}