// NkRefAutosaveModif.h — copie de NkRefAutosave.h ; décide quand sauver la planche ; n'écrit rien, ne lit aucune horloge.
// Trois règles : on ne sauve que si la planche a changé ; pas plus souvent que l'intervalle
// (compté depuis la dernière sauvegarde) ; on sauve à côté du document, jamais dessus.
#pragma once
#include "NKCore/NkTypes.h"
#include "NKContainers/String/NkString.h"

namespace nkref {
	using nkentseu::float32;
	using nkentseu::NkString;

	class NkRefAutosaveModif {
	public:
		explicit NkRefAutosaveModif(float32 intervalSeconds = 60.0f) : mInterval(intervalSeconds) {}

		// La planche vient de changer. SEULE DIFFÉRENCE : le temps écoulé repart de zéro (intervalle compté depuis la dernière modification).
		void Touch() { mDirty = true; mElapsed = 0.0f; }

		// dt secondes se sont écoulées. Un dt nul ou négatif n'avance pas le temps (décision du 10e test).
		// Rend vrai quand il faut écrire le secours maintenant.
		bool Tick(float32 dt) {
			if (dt > 0.0f) mElapsed += dt;
			return mDirty && mElapsed >= mInterval;
		}

		// L'écriture (secours ou manuelle) a réussi : rien n'est plus en attente.
		void Saved() { mDirty = false; mElapsed = 0.0f; }

		bool Pending() const { return mDirty; }

		// Le secours est à côté du document : chemin + ".auto".
		static NkString BackupPath(const NkString &document) {
			NkString p = document.Empty() ? NkString("planche-sans-nom.nkref") : document;
			p += ".auto";
			return p;
		}

	private:
		float32 mInterval = 60.0f;
		float32 mElapsed = 0.0f;
		bool mDirty = false;
	};
} // namespace nkref
