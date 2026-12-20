// test_historique.cpp — onze tests de NkRefHistorique contre le vrai modèle NkRefBoard, sans fenêtre ni image.
#include "NkRefHistorique.h"
#include <cstdio>

using namespace nkref;

static int gEchecs = 0;
static void Verifie(int k, const char *quoi, bool ok) {
	std::printf("%d. %s %s\n", k, quoi, ok ? "OK" : "ECHEC");
	if (!ok) gEchecs++;
}
static NkRefBoard Planche(int n) {           // n images de 100 x 80, posées en (10i, 0)
	NkRefBoard p;
	for (int i = 0; i < n; i++) p.AddItem(NkVec2f{10.0f * (float32)i, 0.0f}, 100, 80, NkString("img.png"));
	return p;
}
static bool Pareil(const NkRefBoard &a, const NkRefBoard &b) {
	if (a.items.Size() != b.items.Size() || a.active != b.active) return false;
	for (usize i = 0; i < a.items.Size(); i++) {
		const NkRefItem &x = a.items[i], &y = b.items[i];
		if (x.id != y.id || x.pos.x != y.pos.x || x.pos.y != y.pos.y || x.selected != y.selected ||
		    x.scale != y.scale || x.rotationDeg != y.rotationDeg || x.mirrorX != y.mirrorX) return false;
	}
	return true;
}
static void Supprimer(NkRefBoard &p, NkRefHistorique &h, int index) {
	h.Avant(p); p.Select(index, false); NkVector<int32> r; p.RemoveSelected(r);
}

int main() {
	{ NkRefHistorique h;
	  Verifie(1, "rien a annuler ni a refaire au depart", !h.PeutAnnuler() && !h.PeutRefaire()); }
	{ NkRefBoard p = Planche(3); NkRefHistorique h;
	  Supprimer(p, h, 1);
	  Verifie(2, "une suppression se fait et peut s'annuler", p.items.Size() == 2 && h.PeutAnnuler());
	  const bool annule = h.Annuler(p);
	  Verifie(3, "son annulation rend l'image supprimee", annule && p.items.Size() == 3 && p.items[1].id == 2);
	  const bool refait = h.Refaire(p);
	  Verifie(4, "refaire supprime de nouveau la meme image", refait && p.items.Size() == 2 && p.items[1].id == 3);
	  h.Annuler(p);
	  Verifie(5, "apres une annulation, un futur existe", h.PeutRefaire());
	  Supprimer(p, h, 0);
	  Verifie(6, "une action nouvelle efface le futur", !h.PeutRefaire() && !h.Refaire(p) && p.items.Size() == 2); }
	{ NkRefBoard p = Planche(2); NkRefHistorique h;
	  p.Select(0, false);
	  for (int pas = 0; pas < 100; pas++) { h.Avant(p, 7); p.MoveSelected(NkVec2f{1.0f, 0.5f}); }
	  h.FinDuGeste();
	  Verifie(7, "un glisser de cent pas tient en une annulation", h.Passe() == 1);
	  h.Annuler(p);
	  Verifie(8, "l'annulation du glisser rend la position de depart",
	          p.items[0].pos.x == 0.0f && p.items[0].pos.y == 0.0f && !h.PeutAnnuler()); }
	{ NkRefBoard p = Planche(2); NkRefHistorique h;
	  p.Select(0, false);
	  for (int pas = 0; pas < 10; pas++) { h.Avant(p, 1); p.MoveSelected(NkVec2f{1.0f, 0.0f}); }
	  h.FinDuGeste();
	  for (int pas = 0; pas < 10; pas++) { h.Avant(p, 1); p.MoveSelected(NkVec2f{0.0f, 1.0f}); }
	  h.FinDuGeste();
	  const bool premier = h.Annuler(p) && p.items[0].pos.x == 10.0f && p.items[0].pos.y == 0.0f;
	  const bool second = h.Annuler(p) && p.items[0].pos.x == 0.0f && p.items[0].pos.y == 0.0f;
	  Verifie(9, "deux gestes font deux annulations", premier && second && !h.PeutAnnuler()); }
	{ NkRefBoard p = Planche(60); NkRefHistorique h(50);
	  for (int i = 0; i < 55; i++) Supprimer(p, h, 0);
	  int annulations = 0; while (h.Annuler(p)) annulations++;
	  // les 5 plus vieux instantanés sont oubliés : on remonte à 55 images, pas à 60
	  Verifie(10, "la pile est bornee a 50, le plus vieux est oublie", annulations == 50 && p.items.Size() == 55); }
	{ NkRefBoard p = Planche(4); NkRefHistorique h;
	  p.Select(2, false);
	  h.Avant(p); p.MoveSelected(NkVec2f{3.0f, 4.0f});
	  const NkRefBoard apres = p;
	  h.Annuler(p); h.Refaire(p);
	  Verifie(11, "annuler puis refaire redonne exactement l'etat", Pareil(p, apres)); }

	if (gEchecs == 0) std::printf("TOUS LES TESTS PASSENT\n");
	return gEchecs == 0 ? 0 : 1;
}
