// semantiques.cpp — les deux façons de compter l'intervalle, côte à côte, sans fenêtre ni disque ni horloge.
#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"
#include <cstdio>

using nkref::NkRefAutosave;
using nkref::NkRefAutosaveModif;

// Le test qui distingue : 600 s sans rien changer, une modification, une seconde.
template <class A> static bool Distingue() {
	A a(60.0f);
	for (int i = 0; i < 600; i++) a.Tick(1.0f);
	a.Touch();
	return a.Tick(1.0f);
}

// « L'artiste part déjeuner » : appels Tick(1.0f) numérotés de 1 à 3600, Touch() juste avant l'appel 150,
// l'artiste part après l'appel 170. Rend le numéro du premier appel (150 ou plus) qui rend vrai, 0 si aucun.
template <class A> static int Dejeuner() {
	A a(60.0f);
	int secours = 0;
	for (int n = 1; n <= 3600; n++) {
		if (n == 150) a.Touch();
		if (a.Tick(1.0f)) {
			a.Saved();
			if (n >= 150 && secours == 0) secours = n;
		}
	}
	return secours;
}

int main() {
	const bool s = Distingue<NkRefAutosave>();
	const bool m = Distingue<NkRefAutosaveModif>();
	std::printf("distingue : sauvegarde %s (Tick rend %s), modification %s (Tick rend %s)\n",
	            s ? "OK" : "ECHEC", s ? "vrai" : "faux", m ? "OK" : "ECHEC", m ? "vrai" : "faux");
	const int ss = Dejeuner<NkRefAutosave>();
	const int sm = Dejeuner<NkRefAutosaveModif>();
	std::printf("depuis la sauvegarde : touche 150, secours %d, fenetre %d, avant le depart : %s\n", ss, ss - 150, ss <= 170 ? "oui" : "non");
	std::printf("depuis la modification : touche 150, secours %d, fenetre %d, avant le depart : %s\n", sm, sm - 150, sm <= 170 ? "oui" : "non");
	return 0;
}
