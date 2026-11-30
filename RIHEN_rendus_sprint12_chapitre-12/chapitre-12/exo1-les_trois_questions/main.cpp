// Exercice 1 — Les trois questions : où cela vit-il, que ne touche-t-on pas, comment saura-t-on.
#include <iostream>
#include <string>
#include <vector>
#include <set>
using namespace std;
int main() {
    string mot; int k = 0;
    if (!(cin >> mot >> k)) { cout << "PURS 0\nA_REVOIR 0\nFILETS_A_POSER 0\nPRETS AUCUN\n"; return 0; }
    set<string> intouchables;
    for (int i = 0; i < k; i++) { string x; cin >> x; intouchables.insert(x); }
    int n = 0; cin >> n;
    int purs = 0, revoir = 0, filets = 0; vector<string> prets;
    for (int i = 0; i < n; i++) {
        string nom; int b, t, e; cin >> nom >> b;
        bool glue = false, decouper = false;
        for (int j = 0; j < b; j++) {
            string x; cin >> x;
            if (x == "FENETRE" || x == "SOURIS" || x == "CLAVIER" || x == "GPU") glue = true;
            else if (x == "DISQUE" || x == "HORLOGE" || x == "RESEAU") decouper = true;
        }
        cin >> t; string premier;
        for (int j = 0; j < t; j++) { string x; cin >> x; if (premier.empty() && intouchables.count(x)) premier = x; }
        cin >> e;
        string lieu = glue ? "GLUE" : decouper ? "DECOUPER" : "FICHIER_PUR";
        if (lieu == "FICHIER_PUR") purs++;
        string touche = premier.empty() ? "INTACT" : "REVOIR " + premier;
        if (!premier.empty()) revoir++;
        string filet = e == 0 ? "FILET_D_ABORD" : "FILET_EXISTANT";
        if (e == 0) filets++;
        if (premier.empty() && e != 0) prets.push_back(nom);
        cout << nom << ' ' << lieu << ' ' << touche << ' ' << filet << '\n';
    }
    cout << "PURS " << purs << "\nA_REVOIR " << revoir << "\nFILETS_A_POSER " << filets << "\nPRETS";
    if (prets.empty()) cout << " AUCUN";
    for (auto &p : prets) cout << ' ' << p;
    cout << '\n';
}
