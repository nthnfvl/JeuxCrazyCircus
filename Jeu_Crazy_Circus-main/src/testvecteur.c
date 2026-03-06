#include <assert.h>

#include "vecteur.h"

static void testBasique() {
	Vecteur v;

	assert(initVecteur(&v, 2));
	assert(taille(&v) == 0);

	assert(ajouter(&v, 5));
	assert(taille(&v) == 1);
	assert(obtenir(&v, 0) == 5);

	modifier(&v, 0, 2);
	assert(taille(&v) == 1);
	assert(obtenir(&v, 0) == 2);

	supprimer(&v, 0);
	assert(taille(&v) == 0);

	detruireVecteur(&v);
}

static void testAvance() {
	Vecteur v;
	assert(initVecteur(&v, 2));
	const int MAX = 10;
	for (int i = 1; i <= MAX; ++i) {
		assert(ajouter(&v, i));
		assert(taille(&v) == i);
		assert(obtenir(&v, i - 1) == i);
	}
	int cpt = 1;
	while (taille(&v) != 0) {
		assert(obtenir(&v, 0) == cpt);
		supprimer(&v, 0);
		assert(taille(&v) == MAX - cpt);
		++cpt;
	}
	assert(cpt == MAX + 1);
	detruireVecteur(&v);
}

static void testRetaille() {
	Vecteur v;
	assert(initVecteur(&v, 2));
	assert(ajouter(&v, 1));
	assert(ajouter(&v, 2));
	assert(taille(&v) == 2);

	assert(retailler(&v, 4));
	assert(taille(&v) == 2);

	assert(retailler(&v, 1));
	assert(taille(&v) == 1);
	assert(obtenir(&v, 0) == 1);
	detruireVecteur(&v);
}

int main() {
	testBasique();
	testAvance();
	testRetaille();
}
