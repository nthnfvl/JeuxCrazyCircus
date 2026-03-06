#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "carte.h"

enum {
    CAPACITE_TEST = 5
};

int initCarte(Carte* carte, int capacite) {
    if (!initVecteur(&carte->bleu, capacite)) return 0;
    if (!initVecteur(&carte->rouge, capacite)) {
        detruireVecteur(&carte->bleu);
        return 0;
    }
    return 1;
}

void detruireCarte(Carte* carte) {
    detruireVecteur(&carte->bleu);
    detruireVecteur(&carte->rouge);
}

int nbAnimaux(const Carte* carte, CarteCouleur couleur) {
    return (couleur == CARTE_BLEU) ? taille(&carte->bleu) : taille(&carte->rouge);
}

ItemV sommet(const Carte* carte, CarteCouleur couleur) {
    const Vecteur* vect = (couleur == CARTE_BLEU) ? &carte->bleu : &carte->rouge;
    return obtenir(vect, taille(vect) - 1);
}

int ordreKI(Carte* carte) {
    if (taille(&carte->bleu) == 0) return 0;
    ItemV animal = obtenir(&carte->bleu, taille(&carte->bleu) - 1);
    supprimer(&carte->bleu, taille(&carte->bleu) - 1);
    return ajouter(&carte->rouge, animal);
}

int ordreLO(Carte* carte) {
    if (taille(&carte->rouge) == 0) return 0;
    ItemV animal = obtenir(&carte->rouge, taille(&carte->rouge) - 1);
    supprimer(&carte->rouge, taille(&carte->rouge) - 1);
    return ajouter(&carte->bleu, animal);
}

int ordreSO(Carte* carte) {
    if (taille(&carte->bleu) == 0 || taille(&carte->rouge) == 0) return 0;
    ItemV animalBleu = obtenir(&carte->bleu, taille(&carte->bleu) - 1);
    ItemV animalRouge = obtenir(&carte->rouge, taille(&carte->rouge) - 1);
    modifier(&carte->bleu, taille(&carte->bleu) - 1, animalRouge);
    modifier(&carte->rouge, taille(&carte->rouge) - 1, animalBleu);
    return 1;
}

int ordreNI(Carte* carte) {
    if (taille(&carte->bleu) <= 1) return 0;
    ItemV animal = obtenir(&carte->bleu, 0);
    supprimer(&carte->bleu, 0);
    return ajouter(&carte->bleu, animal);
}

int ordreMA(Carte* carte) {
    if (taille(&carte->rouge) <= 1) return 0;
    ItemV animal = obtenir(&carte->rouge, 0);
    supprimer(&carte->rouge, 0);
    return ajouter(&carte->rouge, animal);
}

int appliquerOrdre(Carte* carte, const char* ordre) {
    if (strcmp(ordre, "KI") == 0) return ordreKI(carte);
    if (strcmp(ordre, "LO") == 0) return ordreLO(carte);
    if (strcmp(ordre, "SO") == 0) return ordreSO(carte);
    if (strcmp(ordre, "NI") == 0) return ordreNI(carte);
    if (strcmp(ordre, "MA") == 0) return ordreMA(carte);
    return 0;
}

void testCarte() {
    Carte c1, c2;

    assert(initCarte(&c1, 5));
    assert(taille(&c1.bleu) == 0);
    assert(taille(&c1.rouge) == 0);

    assert(ajouter(&c1.bleu, "Lion"));
    assert(ajouter(&c1.bleu, "Tigre"));
    assert(ajouter(&c1.rouge, "Ours"));

    assert(nbAnimaux(&c1, CARTE_BLEU) == 2);
    assert(nbAnimaux(&c1, CARTE_ROUGE) == 1);

    assert(strcmp((char*)sommet(&c1, CARTE_BLEU), "Tigre") == 0);
    assert(strcmp((char*)sommet(&c1, CARTE_ROUGE), "Ours") == 0);

    assert(initCarte(&c2, 5));
    assert(ajouter(&c2.bleu, "A"));
    assert(ajouter(&c2.bleu, "B"));
    assert(ajouter(&c2.rouge, "C"));

    assert(ordreKI(&c2) == 1);
    assert(taille(&c2.bleu) == 1);
    assert(taille(&c2.rouge) == 2);

    assert(ordreLO(&c2) == 1);
    assert(taille(&c2.bleu) == 2);
    assert(taille(&c2.rouge) == 1);

    assert(ordreSO(&c2) == 1);
    assert(strcmp((char*)sommet(&c2, CARTE_BLEU), "C") == 0);
    assert(strcmp((char*)sommet(&c2, CARTE_ROUGE), "B") == 0);

    assert(ordreNI(&c2) == 1);
    assert(strcmp((char*)sommet(&c2, CARTE_BLEU), "A") == 0);

    assert(ordreMA(&c2) == 0);
    assert(ajouter(&c2.rouge, "D"));
    assert(ordreMA(&c2) == 1);

    assert(appliquerOrdre(&c2, "KI"));
    assert(!appliquerOrdre(&c2, "XX"));

    detruireCarte(&c1);
    detruireCarte(&c2);

    printf("testCarte OK\n");
}
