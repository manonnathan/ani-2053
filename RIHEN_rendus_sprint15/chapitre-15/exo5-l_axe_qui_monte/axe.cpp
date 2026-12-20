// axe.cpp — charge zup.dae et yup.dae avec le vrai chargeur COLLADA du dépôt et affiche les sommets.
// yup.dae se refait en une commande : sed 's/Z_UP/Y_UP/' zup.dae > yup.dae
#include "NKRenderer/Mesh/NkDAELoader.h"
#include <cstdio>

using namespace nkentseu;

static void Montre(const char *nom) {
	renderer::NkGLTFMeshData m;
	if (!renderer::LoadDAE(NkString(nom), m)) {
		std::printf("%s : REFUSE\n", nom);
		return;
	}
	std::printf("%s : %u sommets\n", nom, (unsigned)m.vertices.Size());
	for (usize i = 0; i < m.vertices.Size(); ++i) {
		const auto &p = m.vertices[i].pos;
		std::printf("(%g, %g, %g)\n", (double)p.x, (double)p.y, (double)p.z);
	}
}

int main() {
	Montre("zup.dae");
	Montre("yup.dae");
	return 0;
}
