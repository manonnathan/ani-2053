// Exercice 2 — Le composant, chez vous : il décide quand sauver, la glue écrit.
#include <iostream>
#include <string>
using namespace std;
struct Autosave {                       // décide, n'écrit jamais
    long long I = 1, E = 0; bool change = false;
    void Touch() { change = true; }     // ne touche pas à E : l'intervalle part de la dernière sauvegarde
    bool Tick(long long d) { if (d > 0) E += d; return change && E >= I; }
    void Saved() { change = false; E = 0; }
    static string Secours(const string &doc) { return (doc.empty() ? string("planche-sans-nom.nkref") : doc) + ".auto"; }
};
int main() {
    string mot, chemin, cmd; Autosave a; string doc;
    cin >> mot >> a.I >> mot >> chemin;
    doc = chemin == "-" ? "" : chemin;
    long long t = 0; int sauvegardes = 0, echecs = 0; bool disqueOK = true;
    while (cin >> cmd) {
        if (cmd == "TOUCH") a.Touch();
        else if (cmd == "TICK") {
            long long d; cin >> d; if (d > 0) t += d;
            if (a.Tick(d)) {
                if (disqueOK) { cout << t << " SECOURS\n"; sauvegardes++; a.Saved(); }
                else { cout << t << " ECHEC\n"; echecs++; }
            }
        } else if (cmd == "CTRL_S") {
            if (disqueOK) { cout << t << " MANUELLE\n"; a.Saved(); }
            else { cout << t << " MANUELLE_ECHEC\n"; echecs++; }
        } else if (cmd == "DISQUE") { string s; cin >> s; disqueOK = (s == "OK"); }
    }
    cout << "SAUVEGARDES " << sauvegardes << "\nECHECS " << echecs << "\nEN_ATTENTE " << (a.change ? "OUI" : "NON")
         << "\nSECOURS_NOM " << Autosave::Secours(doc) << '\n';
}
