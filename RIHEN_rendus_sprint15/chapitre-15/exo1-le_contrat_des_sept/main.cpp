// Exercice 1 — Le contrat des sept : passe, perte définitive, perte révisable, ou silence du contrat.
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;
int main() {
    long long n = 0; cin >> n;
    map<pair<string, string>, string> contrat;
    for (long long i = 0; i < n; i++) { string f, p, e; cin >> f >> p >> e; contrat[{f, p}] = e; }
    long long m = 0; cin >> m;
    long long portees = 0, def = 0, rev = 0, muettes = 0; vector<string> aDoc; set<string> vus;
    for (long long i = 0; i < m; i++) {
        string f, p; if (!(cin >> f >> p)) break;
        auto it = contrat.find({f, p}); string v;
        if (it == contrat.end()) { v = "MUET"; muettes++; if (vus.insert(f).second) aDoc.push_back(f); }
        else if (it->second == "LU") { v = "PORTE"; portees++; }
        else if (it->second == "FORMAT_NON") { v = "PERDU_DEFINITIF"; def++; }
        else { v = "PERDU_REVISABLE"; rev++; }
        cout << f << ' ' << p << ' ' << v << '\n';
    }
    cout << "PORTEES " << portees << "\nDEFINITIVES " << def << "\nREVISABLES " << rev << "\nMUETTES " << muettes << "\nA_DOCUMENTER";
    if (aDoc.empty()) cout << " AUCUN";
    for (auto &f : aDoc) cout << ' ' << f;
    cout << '\n';
}
