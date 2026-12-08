// test_identite.cpp — la vue 2D par défaut, en plein cadre, est-elle l'identité ?
// On appelle la VRAIE NkView2D::ToProjectionMatrix du moteur (NkRenderer2DTypes.cpp, non recopiée),
// puis on recopie telles quelles les deux étapes du dorsal logiciel : la projection d'un sommet
// et son étalement sur le viewport, en float32.
// Tolérance : une taille passe si son écart maximal est inférieur à 1e-3 pixel.
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include <cmath>
#include <cstdio>

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

struct Mesure { double ecartMax; long long exacts; long long total; };

// Projette chaque point entier (x de 0 à W, y de 0 à H) par la vue v, sur le viewport (0, 0, W, H).
static Mesure Projette(const NkView2D &v, int W, int H) {
	float32 m[16];
	v.ToProjectionMatrix(m);
	const float32 vx = 0.f, vy = 0.f, vw = (float32)W, vh = (float32)H;
	Mesure r{0.0, 0, 0};
	for (int y = 0; y <= H; y++) {
		for (int x = 0; x <= W; x++) {
			const float32 fx = (float32)x, fy = (float32)y;
			const float32 nx = m[0] * fx + m[4] * fy + m[12];
			const float32 ny = m[1] * fx + m[5] * fy + m[13];
			const float32 px = vx + (nx + 1) * 0.5f * vw;
			const float32 py = vy + (1 - ny) * 0.5f * vh;
			const double ex = std::fabs((double)px - x), ey = std::fabs((double)py - y);
			const double e = ex > ey ? ex : ey;
			if (e > r.ecartMax) r.ecartMax = e;
			if (e == 0.0) r.exacts++;
			r.total++;
		}
	}
	return r;
}

static NkView2D VueParDefaut(int W, int H) {
	NkView2D v;
	v.center = {W * 0.5f, H * 0.5f};
	v.size = {(float32)W, (float32)H};
	v.rotation = 0.f;
	return v;
}

int main() {
	const int tailles[4][2] = {{800, 600}, {1280, 720}, {1920, 1080}, {333, 217}};
	bool tout = true;
	for (const auto &t : tailles) {
		const Mesure r = Projette(VueParDefaut(t[0], t[1]), t[0], t[1]);
		const bool ok = r.ecartMax < 1e-3;
		tout = tout && ok;
		std::printf("identite %dx%d : ecart max %.9g pixel, %lld exacts sur %lld %s\n", t[0], t[1], r.ecartMax,
		            r.exacts, r.total, ok ? "OK" : "ECHEC");
	}
	// Le témoin : une vue zoomée deux fois DOIT s'écarter, sinon le test ne sait pas échouer.
	NkView2D zoom;
	zoom.center = {400.f, 300.f};
	zoom.size = {400.f, 300.f};
	zoom.rotation = 0.f;
	const Mesure z = Projette(zoom, 800, 600);
	const bool zok = z.ecartMax > 1.0;
	tout = tout && zok;
	std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n", z.ecartMax, zok ? "OK" : "ECHEC");
	if (tout) std::printf("TOUS LES TESTS PASSENT\n");
	return tout ? 0 : 1;
}
