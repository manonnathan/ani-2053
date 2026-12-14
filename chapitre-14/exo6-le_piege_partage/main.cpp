// Exercice 6 — Le piège partagé : documenté par deux applications, c'est un défaut de la bibliothèque.
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;
struct Correction { string endroit; long long appelants; };
int main() {
    long long n = 0; cin >> n;
    vector<string> ordre; map<string, set<string>> applis; map<string, long long> commentaires;
    for (long long i = 0; i < n; i++) {
        string app, lieu, e; cin >> app >> lieu >> e;
        if (!applis.count(e)) ordre.push_back(e);
        applis[e].insert(app); commentaires[e]++;
    }
    long long m = 0; cin >> m; map<string, Correction> meilleure;
    for (long long i = 0; i < m; i++) {
        string e, endroit; long long a; cin >> e >> endroit >> a;
        auto it = meilleure.find(e);
        if (it == meilleure.end() || a < it->second.appelants) meilleure[e] = {endroit, a};   // égalité : la première reste
    }
    long long biblio = 0, locaux = 0, evites = 0, casse = 0;
    for (auto &e : ordre) {
        long long k = (long long)applis[e].size();
        if (k >= 2) {
            biblio++; evites += commentaires[e];
            cout << e << " BIBLIOTHEQUE " << k << " CORRIGER ";
            auto it = meilleure.find(e);
            if (it == meilleure.end()) cout << "AUCUN\n";
            else { cout << it->second.endroit << " CASSE " << it->second.appelants << '\n'; casse += it->second.appelants; }
        } else { locaux++; cout << e << " LOCAL " << k << '\n'; }
    }
    cout << "BIBLIOTHEQUE " << biblio << "\nLOCAUX " << locaux << "\nCOMMENTAIRES_EVITES " << evites << "\nCASSE_TOTAL " << casse << '\n';
}
