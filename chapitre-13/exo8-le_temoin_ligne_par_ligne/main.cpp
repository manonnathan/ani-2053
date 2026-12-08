// Exercice 8 — Le témoin, ligne par ligne : on enlève une ligne à la fois, de la dernière à la première.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
struct Ligne { int k = 0; string auteur; vector<int> deps; string texte; };
int main() {
    string l0; getline(cin, l0);
    istringstream is0(l0); string m; int r = 0; is0 >> m >> r;
    vector<int> defaut(r); for (auto &d : defaut) is0 >> d;
    string ln; getline(cin, ln); int n = stoi(ln);
    vector<Ligne> L(n + 1); vector<bool> garde(n + 1, true);
    for (int i = 1; i <= n; i++) {
        getline(cin, ln);
        istringstream is(ln); Ligne x; int d; is >> x.k >> x.auteur >> d;
        x.deps.resize(d); for (auto &v : x.deps) is >> v;
        string reste; getline(is, reste);
        size_t p = reste.find_first_not_of(' '); x.texte = p == string::npos ? "" : reste.substr(p);
        L[i] = x;
    }
    int essais = 0, refus = 0; vector<int> decisives;
    for (int k = n; k >= 1; k--) {
        essais++; garde[k] = false;
        bool compile = true;
        for (int j = 1; j <= n && compile; j++)
            if (garde[j]) for (int d : L[j].deps) if (d >= 1 && d <= n && !garde[d]) { compile = false; break; }
        if (!compile) { garde[k] = true; refus++; continue; }
        bool defautLa = true;
        for (int d : defaut) if (d >= 1 && d <= n && !garde[d]) defautLa = false;
        if (!defautLa) { garde[k] = true; decisives.push_back(k); }
    }
    int g = 0;
    for (int i = 1; i <= n; i++) if (garde[i]) { cout << i << ' ' << L[i].texte << '\n'; g++; }
    cout << "LIGNES " << g << "\nESSAIS " << essais << "\nREFUS " << refus << "\nDECISIVES";
    vector<int> dec(decisives.rbegin(), decisives.rend());
    for (int d : dec) cout << ' ' << d;
    cout << '\n';
    int app = 0; for (int d : dec) if (L[d].auteur == "APP") { app = d; break; }
    if (app) cout << "VERDICT REGARDEZ_LIGNE " << app << '\n'; else cout << "VERDICT TEMOIN_A_ENVOYER\n";
}
