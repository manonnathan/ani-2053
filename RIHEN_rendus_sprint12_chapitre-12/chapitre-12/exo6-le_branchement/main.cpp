// Exercice 6 — Le branchement : la sauvegarde automatique branchée naïvement ou à part.
#include <iostream>
#include <string>
using namespace std;
string mode, doc, courant; long long I, E = 0, v = 0, a = 0; bool change = false, etoile = false;
static void secours(long long s) {
    string chemin = courant + ".auto";
    cout << s << " AUTO " << chemin << ' ' << v << '\n';
    if (chemin == doc) a = v;
    change = false; E = 0;
    if (mode == "NAIF") { courant = chemin; etoile = false; }
}
// Les Tick des secondes s de [de, jusqu) ; une seconde 0 n'a pas de Tick.
static void avance(long long de, long long jusqu) {
    long long debut = de < 1 ? 1 : de; long long n = jusqu - debut; if (n <= 0) return;
    if (change) {
        long long k = I - E; if (k < 1) k = 1;
        if (k <= n) { E += k; secours(debut + k - 1); E = n - k; return; }
    }
    E += n;
}
int main() {
    string m; cin >> m >> mode >> m >> I >> m >> doc; courant = doc;
    long long cur = 0, s; string quoi;
    while (cin >> s >> quoi) {
        if (s > cur) { avance(cur, s); cur = s; }
        if (quoi == "FIN") {
            cout << "FIN " << s << "\nCHEMIN_COURANT " << courant << "\nETOILE " << (etoile ? "OUI" : "NON")
                 << "\nDOCUMENT " << a << " SUR " << v << "\nHORS_DOCUMENT " << v - a << '\n';
            return 0;
        }
        if (quoi == "CHANGE") { v++; change = true; etoile = true; }
        else if (quoi == "CTRL_S") {
            cout << s << " MANUEL " << courant << ' ' << v << '\n';
            if (courant == doc) a = v;
            etoile = false; change = false; E = 0;
        }
    }
}
