// Exercice 1 — La mesure d'abord : fichiers, lignes, rapport règles/glue, dossiers, manière de lire.
#include <iostream>
#include <string>
#include <set>
using namespace std;
// k = a / b arrondi à l'entier le plus proche, une moitié vers le haut, en entiers : (2a + b) / (2b).
static long long arrondi(long long a, long long b) { return (2 * a + b) / (2 * b); }
int main() {
    long long n = 0; cin >> n;
    long long f = 0, r = 0, g = 0; set<string> dossiers;
    for (long long i = 0; i < n; i++) {
        string chemin, genre; long long l = 0;
        if (!(cin >> chemin >> l >> genre)) break;
        if (genre == "PROJET") continue;
        f++;
        if (genre == "REGLES") r += l; else g += l;
        size_t p = chemin.rfind('/');
        dossiers.insert(p == string::npos ? string(".") : chemin.substr(0, p));
    }
    string rapport;
    if (r == 0 && g == 0) rapport = "AUCUN";
    else if (r == 0) rapport = "SANS_REGLES";
    else if (g == 0) rapport = "SANS_GLUE";
    else if (g >= r) rapport = "1:" + to_string(arrondi(g, r));
    else rapport = to_string(arrondi(r, g)) + ":1";
    const char *lecture = f == 0 ? "AUCUNE" : dossiers.size() >= 2 ? "PAR_DOSSIERS" : "BOUT_EN_BOUT";
    cout << "FICHIERS " << f << "\nLIGNES " << r + g << "\nREGLES " << r << "\nGLUE " << g << "\nRAPPORT " << rapport
         << "\nDOSSIERS " << dossiers.size() << "\nLECTURE " << lecture << '\n';
}
