// Exercice 2 — Le format le plus pauvre : le STL binaire reconnu à sa taille, et ce qu'il garde.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string ligne; unsigned long long binaires = 0, textes = 0, sommets = 0;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string genre; if (!(is >> genre)) continue;
        if (genre == "FICHIER") {
            string nom; unsigned long long taille = 0, n = 0; is >> nom >> taille >> n;
            if (taille >= 84 && taille == 84ULL + 50ULL * n) {        // 64 bits : 50 × 4 294 967 295 tient
                cout << nom << " BINAIRE " << n << " TRIANGLES " << 3 * n << " SOMMETS\n";
                binaires++; sommets += 3 * n;
            } else { cout << nom << " TEXTE\n"; textes++; }
        } else if (genre == "EXPORT") {
            string nom; unsigned long long t = 0; is >> nom >> t;
            cout << nom << " TAILLE " << 84ULL + 50ULL * t << '\n';
        } else if (genre == "SOURCE") {
            vector<string> garde, perdu; string p;
            while (is >> p) (p == "POSITION" || p == "NORMALE" ? garde : perdu).push_back(p);
            cout << "GARDE"; if (garde.empty()) cout << " AUCUNE"; for (auto &x : garde) cout << ' ' << x;
            cout << "\nPERDU"; if (perdu.empty()) cout << " AUCUNE"; for (auto &x : perdu) cout << ' ' << x;
            cout << '\n';
        }
    }
    cout << "BINAIRES " << binaires << "\nTEXTES " << textes << "\nSOMMETS " << sommets << '\n';
}
