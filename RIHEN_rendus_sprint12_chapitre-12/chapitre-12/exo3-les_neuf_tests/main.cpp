// Exercice 3 — Les neuf tests, passés sur des variantes fautives du composant.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
using namespace std;
struct Variante {
    set<string> f; long long I = 60, E = 0; bool change = false;
    bool a(const char *x) const { return f.count(x) > 0; }
    void Touch() { change = true; if (a("DEPUIS_MODIF")) E = 0; }
    bool Tick(long long d) {
        if (a("ZERO_IGNORE") && d <= 0) return false;
        if (d > 0 || (d < 0 && a("NEGATIF_COMPTE"))) E += d;
        bool sale = a("SANS_SALETE") ? true : change;
        bool temps = a("STRICT") ? E > I : E >= I;
        return sale && temps;
    }
    void Saved() { if (!a("SAVED_GARDE_SALETE")) change = false; if (!a("SAVED_GARDE_TEMPS")) E = 0; }
    string Secours(const string &doc) const {
        if (a("SECOURS_FIXE")) return "secours.nkref.auto";
        if (a("SECOURS_EST_DOC")) return doc;
        if (a("SANS_NOM_VIDE") && doc.empty()) return "";
        return (doc.empty() ? string("planche-sans-nom.nkref") : doc) + ".auto";
    }
};
static bool jamais(Variante &v, int k) { bool vu = false; for (int i = 0; i < k; i++) if (v.Tick(1)) vu = true; return !vu; }
int main() {
    string ligne; int detectes = 0, non = 0; vector<string> angle;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string nom, x; if (!(is >> nom)) continue;
        set<string> f; while (is >> x) if (x != "AUCUN") f.insert(x);
        bool ok[10];
        { Variante v; v.f = f; v.I = 60; ok[1] = jamais(v, 3600); }
        { Variante v; v.f = f; v.I = 60; v.Touch(); ok[2] = jamais(v, 59); ok[3] = v.Tick(1); }
        { Variante v; v.f = f; v.I = 60; v.Touch(); for (int i = 0; i < 60; i++) v.Tick(1); v.Saved();
          ok[4] = jamais(v, 120); v.Touch(); ok[5] = v.Tick(0); }
        { Variante v; v.f = f; v.I = 10; v.Touch(); v.Saved(); ok[6] = jamais(v, 100); }
        { Variante v; v.f = f; const string p = "D:/planches/personnages.nkref"; string s = v.Secours(p);
          ok[7] = s != p; ok[8] = s.compare(0, p.size(), p) == 0 && s.size() >= p.size(); ok[9] = !v.Secours("").empty(); }
        vector<int> ko; for (int i = 1; i <= 9; i++) if (!ok[i]) ko.push_back(i);
        if (ko.empty()) cout << nom << " PASSE\n";
        else { cout << nom << " ECHOUE"; for (int i : ko) cout << ' ' << i; cout << '\n'; }
        if (!f.empty()) { if (ko.empty()) { non++; angle.push_back(nom); } else detectes++; }
    }
    cout << "DETECTES " << detectes << "\nNON_DETECTES " << non << "\nANGLE_MORT";
    if (angle.empty()) cout << " AUCUN";
    for (auto &n : angle) cout << ' ' << n;
    cout << '\n';
}
