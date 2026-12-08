// Exercice 2 — Le membre écrit et jamais lu.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;
int main() {
    vector<string> ordre; set<string> declares;
    map<string, string> premiereEcriture; set<string> lus, appels;
    map<string, vector<string>> getters;   // membre -> getters
    long long ignores = 0; string ligne;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string lieu, genre;
        if (!(is >> lieu >> genre)) continue;
        if (genre == "COMMENTE") { ignores++; continue; }
        if (genre == "DECL") { string m; is >> m; if (!declares.count(m)) { declares.insert(m); ordre.push_back(m); } }
        else if (genre == "ECRIT") { string m; is >> m; if (!premiereEcriture.count(m)) premiereEcriture[m] = lieu; }
        else if (genre == "LU") { string m; is >> m; lus.insert(m); }
        else if (genre == "GETTER") { string g, m; is >> g >> m; getters[m].push_back(g); }
        else if (genre == "APPEL") { string g; is >> g; appels.insert(g); }
    }
    long long morts = 0;
    for (auto &m : ordre) {
        if (!premiereEcriture.count(m)) { cout << m << " JAMAIS_ECRIT\n"; continue; }
        bool vivant = lus.count(m) > 0;
        for (auto &g : getters[m]) if (appels.count(g)) vivant = true;
        if (vivant) cout << m << " VIVANT\n";
        else { cout << m << " MORT " << premiereEcriture[m] << '\n'; morts++; }
    }
    cout << "MORTS " << morts << "\nIGNORES " << ignores << '\n';
}
