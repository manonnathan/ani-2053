// Exercice 9 — Le premier consommateur : ce que l'éditeur calcule lui-même révèle les manques du moteur.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;
int main() {
    set<string> offres; vector<string> ordre; map<string, long long> calculs; long long appels = 0; string ligne;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string a, b, c; if (!(is >> a >> b)) continue;
        if (a == "OFFRE") { offres.insert(b); continue; }
        is >> c;
        if (b == "CALCULE") { if (!calculs.count(c)) ordre.push_back(c); calculs[c]++; }
        else if (b == "APPELLE") appels++;
    }
    long long manques = 0, doublons = 0, max = 0; string premier = "AUCUN";
    for (auto &nom : ordre) {
        bool doublon = offres.count(nom) > 0;
        cout << nom << (doublon ? " DOUBLON " : " MANQUE ") << calculs[nom] << '\n';
        if (doublon) doublons++;
        else { manques++; if (calculs[nom] > max) { max = calculs[nom]; premier = nom; } }
    }
    cout << "APPELS " << appels << "\nMANQUES " << manques << "\nDOUBLONS " << doublons << "\nPREMIER_MANQUE " << premier << '\n';
}
