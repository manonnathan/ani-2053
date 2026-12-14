// Exercice 3 — La carte d'Unkeny : les dossiers de premier niveau, leur taille, et celui qui a débordé.
#include <iostream>
#include <string>
#include <map>
using namespace std;
int main() {
    map<string, long long> d; long long racine = 0, fichiers = 0; string ligne;
    while (getline(cin, ligne)) {
        while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' ')) ligne.pop_back();
        size_t s = ligne.find_first_not_of(' ');
        if (s == string::npos) continue;
        ligne = ligne.substr(s);
        fichiers++;
        size_t p = ligne.find('/');
        if (p == string::npos) racine++; else d[ligne.substr(0, p)]++;   // map : ordre des codes ASCII
    }
    string deborde = "AUCUN";
    if (d.size() >= 2) {
        string tete; long long max = -1; bool egalite = false;
        for (auto &e : d) {
            if (e.second > max) { max = e.second; tete = e.first; egalite = false; }
            else if (e.second == max) egalite = true;
        }
        bool trois = true;
        for (auto &e : d) if (e.first != tete && max < 3 * e.second) trois = false;
        if (!egalite && max >= 6 && trois) deborde = tete;
    }
    for (auto &e : d) cout << e.first << ' ' << e.second << '\n';
    cout << "RACINE " << racine << "\nDOSSIERS " << d.size() << "\nFICHIERS " << fichiers << "\nDEBORDE " << deborde << '\n';
}
