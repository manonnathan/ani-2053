// Exercice 7 — La mesure avant le choix : une pile d'instantanés tient-elle dans le budget ?
#include <iostream>
#include <cstdio>
using namespace std;
int main() {
    unsigned long long taille = 0, prof = 0, budget = 0, n = 0, planches = 0;
    cin >> taille >> prof >> budget;
    const unsigned long long parElem = taille * prof;
    while (cin >> n) {
        const unsigned long long c = taille * n * prof;           // jusqu'à 10^14 : 64 bits
        // centièmes de Mio, arrondis au plus proche, moitié vers le haut, en entiers : (200c + D) / 2D
        const unsigned long long D = 1048576ULL;
        const unsigned long long cent = (200ULL * c + D) / (2ULL * D);
        char mio[32]; snprintf(mio, sizeof mio, "%llu.%02llu", cent / 100, cent % 100);
        cout << n << " COUT " << c << " MIO " << mio << " VERDICT " << (c <= budget ? "INSTANTANE" : "INVERSE") << '\n';
        planches++;
    }
    cout << "PLANCHES " << planches << "\nPAR_ELEMENT " << parElem << "\nSEUIL " << budget / parElem << '\n';
}
