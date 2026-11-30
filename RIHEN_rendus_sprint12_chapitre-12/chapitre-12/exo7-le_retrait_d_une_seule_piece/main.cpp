// Exercice 7 — Le retrait d'une seule pièce : ce qu'une modification peut casser.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
struct Patch { string nom; long long lignes = 0, contacts = 0, touchees = 0; };
int main() {
    vector<Patch> p; string ligne; bool existant = false, dansBloc = false;
    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        size_t i = ligne.find_first_not_of(" \t");
        if (i == string::npos) continue;
        string l = ligne.substr(i);
        if (l.rfind("PATCH", 0) == 0 && (l.size() == 5 || l[5] == ' ' || l[5] == '\t')) {
            istringstream is(l); string m, nom; is >> m >> nom; p.push_back({nom}); dansBloc = false; existant = false; continue;
        }
        if (l.rfind("FICHIER", 0) == 0 && (l.size() == 7 || l[7] == ' ' || l[7] == '\t')) {
            istringstream is(l); string m, nom, genre; is >> m >> nom >> genre; existant = (genre == "EXISTANT"); dansBloc = false; continue;
        }
        if (p.empty()) continue;
        char c = l[0];
        if (c == '=') { dansBloc = false; continue; }
        if (c == '+' || c == '-') {
            p.back().lignes++;
            if (existant) {
                if (!dansBloc) { p.back().contacts++; dansBloc = true; }
                if (c == '-') p.back().touchees++;
            }
        }
    }
    if (p.empty()) { cout << "AUCUN\n"; return 0; }
    size_t sur = 0, court = 0;
    for (size_t i = 0; i < p.size(); i++) {
        long long r = p[i].contacts + p[i].touchees;
        cout << p[i].nom << " LIGNES " << p[i].lignes << " CONTACTS " << p[i].contacts << " TOUCHEES " << p[i].touchees
             << " RISQUE " << r << " VERDICT " << (p[i].touchees == 0 ? "AJOUT" : "MODIFICATION") << '\n';
        if (r < p[sur].contacts + p[sur].touchees) sur = i;
        if (p[i].lignes < p[court].lignes) court = i;
    }
    cout << "LE_PLUS_SUR " << p[sur].nom << "\nLE_PLUS_COURT " << p[court].nom << '\n';
}
