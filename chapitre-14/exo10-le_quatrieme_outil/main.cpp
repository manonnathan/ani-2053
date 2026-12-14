// Exercice 10 — Le quatrième outil : les quatre pas ont-ils été tenus, dans l'ordre, en deux heures ?
#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
int main() {
    vector<pair<long long, string>> l; long long m; string a;
    while (cin >> m >> a) { l.push_back({m, a}); if (a == "FIN") break; }
    map<string, long long> duree; map<string, size_t> premiere;
    long long avantCarte = 0; bool carteVue = false;
    for (size_t i = 0; i < l.size(); i++) {
        const string &act = l[i].second;
        if (act == "FIN") break;
        long long d = i + 1 < l.size() ? l[i + 1].first - l[i].first : 0;
        duree[act] += d;
        if (!premiere.count(act)) premiere[act] = i;
        if (act == "CARTE") carteVue = true;
        if (act == "SOURCE" && !carteVue) avantCarte += d;
    }
    const char *pas[4] = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
    int livrables = 0; for (auto p : pas) if (premiere.count(p)) livrables++;
    long long temps = l.empty() ? 0 : l.back().first - l.front().first;
    string v;
    if (livrables < 4) v = "INCOMPLET";
    else if (!(premiere["MESURE"] < premiere["CARTE"] && premiere["CARTE"] < premiere["LISTE"] && premiere["LISTE"] < premiere["PROPOSITION"])) v = "DESORDRE";
    else if (avantCarte > 0) v = "SOURCE_TROP_TOT";
    else if (temps > 120) v = "HORS_TEMPS";
    else v = "METHODE_TENUE";
    for (auto p : pas) cout << p << ' ' << duree[p] << '\n';
    cout << "SOURCE " << duree["SOURCE"] << "\nSOURCE_AVANT_CARTE " << avantCarte << "\nLIVRABLES " << livrables << "\nTEMPS " << temps << "\nVERDICT " << v << '\n';
}
