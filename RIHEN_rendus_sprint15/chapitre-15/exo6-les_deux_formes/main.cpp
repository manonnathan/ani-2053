// Exercice 6 — Les deux formes : commande inverse ou instantané, opération par opération.
#include <iostream>
#include <string>
#include <set>
using namespace std;
int main() {
    long long n = 0, taille = 0, m = 0; cin >> n >> taille >> m;
    long long totInv = 0, totInst = 0, cheres = 0; set<string> genres;
    for (long long i = 0; i < m; i++) {
        string op; long long k = 0; if (!(cin >> op)) break;
        if (op != "REORDONNER") cin >> k;
        long long inv = 0;
        if (op == "DEPLACER") inv = 8 + 4 * k;
        else if (op == "TOURNER") inv = 4 + 4 * k;
        else if (op == "REORDONNER") inv = 8;
        else if (op == "SUPPRIMER") inv = k * (taille + 4);
        else if (op == "RANGER") inv = 12 * k;
        else if (op == "AJOUTER") inv = 4 * k;
        const long long inst = n * taille;                    // l'état d'avant l'opération
        const bool inverse = inv < inst;
        if (!inverse) cheres++;
        genres.insert(op); totInv += inv; totInst += inst;
        cout << op << " INVERSE " << inv << " INSTANTANE " << inst << " RETENU " << (inverse ? "INVERSE" : "INSTANTANE") << '\n';
        if (op == "SUPPRIMER") n -= k; else if (op == "AJOUTER") n += k;
    }
    cout << "TOTAL_INVERSE " << totInv << "\nTOTAL_INSTANTANE " << totInst << "\nINVERSES_A_ECRIRE " << genres.size()
         << "\nPLUS_CHERES " << cheres << "\nELEMENTS " << n << '\n';
}
