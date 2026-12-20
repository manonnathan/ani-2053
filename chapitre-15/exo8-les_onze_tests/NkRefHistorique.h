// NkRefHistorique.h — annulation par instantanés de la planche NkRef.
// Un instantané copie items et active, rien d'autre. L'historique ne connaît ni texture, ni fenêtre,
// ni fichier : le modèle NkRefBoard ne porte pas les octets des images, copier la planche est bon marché.
// Les trois règles : un instantané nouveau vide le futur ; un geste (glisser) n'empile qu'un instantané ;
// la pile est bornée, on oublie le plus vieux.
#pragma once
#include "NkRef/NkRefBoard.h"

namespace nkref {
	using nkentseu::int32;
	using nkentseu::uint32;
	using nkentseu::usize;
	using nkentseu::NkVector;

	class NkRefHistorique {
	public:
		struct Instantane {
			NkVector<NkRefItem> items;
			int32 active = -1;
		};

		explicit NkRefHistorique(usize profondeur = 50) : mProfondeur(profondeur < 1 ? 1 : profondeur) {}

		// À appeler AVANT de modifier la planche. geste = 0 : action isolée ; deux Avant du même geste
		// non nul, sans FinDuGeste ni annulation entre eux, n'empilent qu'un instantané.
		void Avant(const NkRefBoard &planche, uint32 geste = 0) {
			if (geste != 0 && geste == mGeste && !mPasse.Empty()) return;
			mGeste = geste;
			mPasse.PushBack(Prendre(planche));
			mFutur.Clear();                                   // une action nouvelle efface le futur
			while (mPasse.Size() > mProfondeur) mPasse.RemoveAt(0);   // on oublie le plus vieux
		}
		void FinDuGeste() { mGeste = 0; }

		bool PeutAnnuler() const { return !mPasse.Empty(); }
		bool PeutRefaire() const { return !mFutur.Empty(); }

		bool Annuler(NkRefBoard &planche) {
			if (mPasse.Empty()) return false;
			mFutur.PushBack(Prendre(planche));
			Rendre(planche, mPasse[mPasse.Size() - 1]);
			mPasse.RemoveAt(mPasse.Size() - 1);
			mGeste = 0;
			return true;
		}
		bool Refaire(NkRefBoard &planche) {
			if (mFutur.Empty()) return false;
			mPasse.PushBack(Prendre(planche));
			Rendre(planche, mFutur[mFutur.Size() - 1]);
			mFutur.RemoveAt(mFutur.Size() - 1);
			mGeste = 0;
			return true;
		}
		void Vider() { mPasse.Clear(); mFutur.Clear(); mGeste = 0; }

		usize Passe() const { return mPasse.Size(); }
		usize Futur() const { return mFutur.Size(); }

	private:
		static Instantane Prendre(const NkRefBoard &p) { Instantane s; s.items = p.items; s.active = p.active; return s; }
		static void Rendre(NkRefBoard &p, const Instantane &s) { p.items = s.items; p.active = s.active; }

		NkVector<Instantane> mPasse, mFutur;
		usize mProfondeur;
		uint32 mGeste = 0;
	};
} // namespace nkref
