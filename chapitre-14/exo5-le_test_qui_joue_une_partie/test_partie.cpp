// test_partie.cpp : une partie complete de NkDames, sans fenetre, avec les vraies regles du depot.
#include "Dames/NkDamesRegles.h"
#include <cstdio>
using namespace nkentseu;
using namespace nkentseu::jeux;
// Joue le premier coup legal a chaque tour ; rend le nombre de coups, ou -1 si un coup est refuse.
static int Partie(NkDamesPartie &p, NkDamesCamp &g, bool &finie) {
	NkVector<NkDamesCoup> coups; int n = 0; finie = false;
	while (n <= 1000 && !(finie = p.EstTerminee(g))) {
		coups.Clear(); p.CoupsLegaux(coups);
		if (coups.Empty() || !p.Jouer(coups[0])) return -1;
		n++;
	}
	return n;
}
int main() {
	NkDamesPartie p; NkDamesCamp g = NkDamesCamp::NK_BLANC; bool finie = false;
	const int n = Partie(p, g, finie);
	NkVector<NkDamesCoup> reste; p.CoupsLegaux(reste);
	const bool ok = n > 0 && n <= 1000 && finie && reste.Empty() && g != p.Trait();
	const char *nom = g == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR";
	std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n", n,
	            (int)p.CompterPieces(NkDamesCamp::NK_BLANC), (int)p.CompterPieces(NkDamesCamp::NK_NOIR), nom, ok ? "OK" : "ECHEC");
	NkDamesPartie q; NkDamesCamp g2 = NkDamesCamp::NK_BLANC; bool finie2 = false;
	const int n2 = Partie(q, g2, finie2);
	const bool pareil = n2 == n && g2 == g && finie2 == finie;
	std::printf(pareil ? "rejouee : identique OK\n" : "rejouee : differente ECHEC\n");
	if (ok && pareil) std::printf("TOUS LES TESTS PASSENT\n");
	return ok && pareil ? 0 : 1;
}
