// test_autosave.cpp — dix tests de NkRefAutosave, sans fenêtre, sans disque, sans horloge :
// le temps est donné à Tick, toujours par pas de 1.0f (1/60 en float32 ne fait pas 60 s en 3600 pas).
#include "NkRefAutosave.h"
#include <cstdio>
#include <cstring>

using nkref::NkRefAutosave;
using nkref::NkString;

static int gEchecs = 0;
static void Verifie(int k, const char *quoi, bool ok) {
	std::printf("%d. %s %s\n", k, quoi, ok ? "OK" : "ECHEC");
	if (!ok) gEchecs++;
}
// Rend vrai si aucun des n appels Tick(1.0f) ne demande de sauver.
static bool Jamais(NkRefAutosave &a, int n) {
	bool vu = false;
	for (int i = 0; i < n; i++) if (a.Tick(1.0f)) vu = true;
	return !vu;
}

int main() {
	{ NkRefAutosave a(60.0f);
	  Verifie(1, "sans modification, aucune sauvegarde en une heure", Jamais(a, 3600)); }
	{ NkRefAutosave a(60.0f); a.Touch();
	  Verifie(2, "une modification n'est pas sauvee avant l'intervalle", Jamais(a, 59));
	  Verifie(3, "elle l'est a l'intervalle", a.Tick(1.0f)); }
	{ NkRefAutosave a(60.0f); a.Touch();
	  for (int i = 0; i < 60; i++) a.Tick(1.0f);
	  a.Saved();
	  Verifie(4, "apres une sauvegarde, plus rien sans modification", Jamais(a, 120));
	  a.Touch();
	  Verifie(5, "apres une longue attente, une modification est sauvee tout de suite", a.Tick(0.0f)); }
	{ NkRefAutosave a(10.0f); a.Touch(); a.Saved();
	  Verifie(6, "Saved() annule une sauvegarde en attente", Jamais(a, 100)); }
	{ const NkString doc("D:/planches/personnages.nkref");
	  const NkString b = NkRefAutosave::BackupPath(doc);
	  Verifie(7, "le secours n'est pas le document", std::strcmp(b.CStr(), doc.CStr()) != 0);
	  Verifie(8, "le secours commence par le chemin du document", std::strncmp(b.CStr(), doc.CStr(), std::strlen(doc.CStr())) == 0);
	  Verifie(9, "une planche sans nom a quand meme un secours", !NkRefAutosave::BackupPath(NkString()).Empty()); }
	{ // Dixième cas, que les neuf ne couvrent pas : un temps négatif (horloge recalée, trame
	  // mal mesurée). Il ne doit ni rapprocher ni éloigner la sauvegarde.
	  NkRefAutosave a(60.0f); a.Touch();
	  a.Tick(50.0f);
	  const bool negatifIgnore = !a.Tick(-100.0f);
	  const bool aLHeure = a.Tick(10.0f);          // 50 + 10 = 60 : sauvegarde due
	  Verifie(10, "un temps negatif ne recule pas la sauvegarde", negatifIgnore && aLHeure); }

	if (gEchecs == 0) std::printf("TOUS LES TESTS PASSENT\n");
	else std::printf("%d TEST(S) EN ECHEC\n", gEchecs);
	return gEchecs == 0 ? 0 : 1;
}
