#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include "paquet.h"

enum {
    CAPACITE_INITIALE = 1,
    TAILLE_CHAINE_VIDE = 1
};

static void echanger(ItemV* a, ItemV* b) {
    ItemV tmp = *a;
    *a = *b;
    *b = tmp;
}

static void melangerPaquet(Vecteur* vecteur) {
    int n = taille(vecteur);
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        ItemV temp = obtenir(vecteur, i);
        modifier(vecteur, i, obtenir(vecteur, j));
        modifier(vecteur, j, temp);
    }
}

Carte* creerCarteDepuisPermutation(ItemV* permutation, int permSize) {
    if (!permutation || permSize <= 0) return NULL;

    Carte* carte = malloc(sizeof(Carte));
    if (!carte) return NULL;

    if (!initVecteur(&carte->bleu, CAPACITE_INITIALE)) { free(carte); return NULL; }
    if (!initVecteur(&carte->rouge, CAPACITE_INITIALE)) { detruireVecteur(&carte->bleu); free(carte); return NULL; }

    int i = 0;
    while (i < permSize && permutation[i] != NULL) {
        ajouter(&carte->bleu, permutation[i]);
        i++;
    }
    i++;
    while (i < permSize) {
        ajouter(&carte->rouge, permutation[i]);
        i++;
    }
    return carte;
}

void genererPermutations(ItemV* tableau, int permSize, Paquet* paquet) {
    if (permSize <= 0) return;

    int* compteur = calloc(permSize, sizeof(int));
    if (!compteur) return;

    Carte* carte = creerCarteDepuisPermutation(tableau, permSize);
    if (carte) ajouter(&paquet->paquet, carte);

    int i = 0;
    while (i < permSize) {
        if (compteur[i] < i) {
            if (i % 2 == 0) echanger(&tableau[0], &tableau[i]);
            else echanger(&tableau[compteur[i]], &tableau[i]);

            carte = creerCarteDepuisPermutation(tableau, permSize);
            if (carte) ajouter(&paquet->paquet, carte);

            compteur[i]++;
            i = 0;
        }
        else {
            compteur[i] = 0;
            i++;
        }
    }
    free(compteur);
}

int initPaquet(Paquet* paquet, char** animaux, int nbAnimaux) {
    int capacitePaquet = 1;
    for (int i = 2; i <= nbAnimaux + 1; i++) capacitePaquet *= i;

    if (!initVecteur(&paquet->paquet, capacitePaquet)) return 0;

    int permSize = nbAnimaux + TAILLE_CHAINE_VIDE;
    ItemV* tableau = malloc(permSize * sizeof(ItemV));
    if (!tableau) return 0;

    for (int i = 0; i < nbAnimaux; i++) tableau[i] = animaux[i];
    tableau[nbAnimaux] = NULL;

    genererPermutations(tableau, permSize, paquet);
    free(tableau);

    srand((unsigned int)time(NULL));
    melangerPaquet(&paquet->paquet);
    return 1;
}

Carte* tirerCarte(Paquet* paquet) {
    if (taille(&paquet->paquet) == 0) return NULL;
    Carte* carte = (Carte*)obtenir(&paquet->paquet, 0);
    supprimer(&paquet->paquet, 0);
    return carte;
}

void detruirePaquet(Paquet* paquet) {
    for (int i = 0; i < taille(&paquet->paquet); i++) {
        Carte* carte = (Carte*)obtenir(&paquet->paquet, i);
        detruireCarte(carte);
        free(carte);
    }
    detruireVecteur(&paquet->paquet);
}

void afficher_toutes_les_cartes_complet(const Paquet* paquet) {
    int nb = taille(&paquet->paquet);

    for (int i = 0; i < nb; i++) {
        Carte* carte = (Carte*)obtenir(&paquet->paquet, i);
        printf("CARTE %d :\n", i + 1);

        printf("BLEU : ");
        int nbBleu = taille(&carte->bleu);
        if (nbBleu == 0) printf("(vide)");
        for (int j = 0; j < nbBleu; j++) {
            printf("%s ", (char*)obtenir(&carte->bleu, j));
        }
        printf("\n");

        printf("ROUGE : ");
        int nbRouge = taille(&carte->rouge);
        if (nbRouge == 0) printf("(vide)");
        for (int j = 0; j < nbRouge; j++) {
            printf("%s ", (char*)obtenir(&carte->rouge, j));
        }
        printf("\n\n");
    }
}

void testPaquet() {
    Paquet p;
    char* animaux[] = { "Lion", "Tigre" };

    assert(initPaquet(&p, animaux, 2));
    assert(taille(&p.paquet) > 0);

    int nbCartesInitial = taille(&p.paquet);
    Carte* carte = tirerCarte(&p);

    assert(carte != NULL);
    assert(taille(&p.paquet) == nbCartesInitial - 1);

    int animauxBleu = taille(&carte->bleu);
    int animauxRouge = taille(&carte->rouge);
    assert(animauxBleu + animauxRouge == 2);

    detruireCarte(carte);
    free(carte);

    while (taille(&p.paquet) > 0) {
        carte = tirerCarte(&p);
        assert(carte != NULL);

        animauxBleu = taille(&carte->bleu);
        animauxRouge = taille(&carte->rouge);
        assert(animauxBleu + animauxRouge == 2);

        detruireCarte(carte);
        free(carte);
    }

    assert(taille(&p.paquet) == 0);
    carte = tirerCarte(&p);
    assert(carte == NULL);

    detruirePaquet(&p);

    printf("testPaquet OK\n");
}