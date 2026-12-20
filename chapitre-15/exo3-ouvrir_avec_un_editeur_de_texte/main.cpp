// Exercice 3 — Ouvrir un OBJ avec un éditeur de texte : compter, trianguler, voir si les UV servent.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string ligne; long long v = 0, vt = 0, vn = 0, f = 0, tri = 0; bool uv = false; vector<string> objets;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string mot; if (!(is >> mot)) continue;
        if (mot == "v") v++;
        else if (mot == "vt") vt++;
        else if (mot == "vn") vn++;
        else if (mot == "o") { string nom; is >> nom; objets.push_back(nom); }
        else if (mot == "f") {
            f++; long long k = 0; string coin;
            while (is >> coin) {
                k++;
                size_t a = coin.find('/');                       // a/b, a//c, a/b/c : b est entre les deux barres
                if (a != string::npos) {
                    size_t b = coin.find('/', a + 1);
                    string ub = coin.substr(a + 1, b == string::npos ? string::npos : b - a - 1);
                    if (!ub.empty()) uv = true;
                }
            }
            if (k >= 3) tri += k - 2;                            // éventail
        }
    }
    cout << "SOMMETS " << v << "\nUV " << vt << "\nNORMALES " << vn << "\nFACES " << f << "\nTRIANGLES " << tri
         << "\nUV_UTILISEES " << (uv ? "OUI" : "NON") << "\nOBJETS " << objets.size();
    for (auto &o : objets) cout << ' ' << o;
    cout << '\n';
}
