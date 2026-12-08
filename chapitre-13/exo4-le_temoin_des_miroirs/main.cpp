// Exercice 4 — Le témoin des miroirs : ce que le témoin attend, ce que le moteur donne.
#include <iostream>
#include <string>
using namespace std;
int main() {
    string m, moteur; cin >> m >> moteur;
    const bool corrige = (moteur == "AVEC_CORRECTION");
    int n = 0; cin >> n; int echecs = 0, aveugles = 0;
    for (int i = 0; i < n; i++) {
        string nom; long long x, y, w, h; int fx, fy;
        cin >> nom >> x >> y >> w >> h >> fx >> fy;
        // ce que le témoin attend : l'échange se fait dans le rectangle du sprite
        long long eu0 = x, ev0 = y, eu1 = x + w, ev1 = y + h;
        if (fx) { eu0 = x + w; eu1 = x; }
        if (fy) { ev0 = y + h; ev1 = y; }
        // ce que le moteur donne
        long long u0 = x, v0 = y, u1 = x + w, v1 = y + h;
        if (corrige) { u0 = eu0; v0 = ev0; u1 = eu1; v1 = ev1; }
        string verdict;
        if (!fx && !fy) { verdict = "AVEUGLE"; aveugles++; }
        else if (u0 == eu0 && v0 == ev0 && u1 == eu1 && v1 == ev1) verdict = "OK";
        else { verdict = "ECHEC"; echecs++; }
        cout << nom << ' ' << u0 << ' ' << v0 << ' ' << u1 << ' ' << v1 << ' ' << verdict << '\n';
    }
    cout << "ECHECS " << echecs << "\nAVEUGLES " << aveugles << "\nDEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';
}
