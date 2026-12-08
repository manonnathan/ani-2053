// temoin.cpp — NkThreadPool::EnqueuePriority fait-il passer la tâche haute avant la basse ?
// Un seul ouvrier ; sa première tâche attend un feu (NkSemaphore à zéro), pour que les deux
// tâches suivantes s'empilent sans commencer. On essaie les deux ordres de soumission.
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>

using namespace nkentseu::threading;

static bool Essai(bool basseDabord) {
	NkThreadPool pool(1);
	NkSemaphore feu(0), parti(0);
	const char *ordre[2] = {"?", "?"};
	int n = 0;
	pool.Enqueue([&]() { parti.Release(); feu.Acquire(); });
	parti.Acquire();                       // l'ouvrier est occupé : la suite s'empile
	auto basse = [&]() { ordre[n++] = "basse"; };
	auto haute = [&]() { ordre[n++] = "haute"; };
	if (basseDabord) { pool.EnqueuePriority(basse, -2); pool.EnqueuePriority(haute, +2); }
	else { pool.EnqueuePriority(haute, +2); pool.EnqueuePriority(basse, -2); }
	feu.Release();
	pool.Join();
	const bool ok = n == 2 && ordre[0][0] == 'h' && ordre[1][0] == 'b';
	std::printf("%s soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
	            basseDabord ? "basse" : "haute", ordre[0], ordre[1], ok ? "OK" : "ECHEC");
	return ok;
}

int main() {
	const bool a = Essai(true);
	const bool b = Essai(false);
	return a && b ? 0 : 1;
}
