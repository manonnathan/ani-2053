// Exercice 9 — Le douzième test : annuler au milieu d'un geste, rejoué exactement.
#include <iostream>
#include <deque>
#include <vector>
#include <string>
using namespace std;
int main() {
    long long prof = 1, valeur = 0; cin >> prof >> valeur;
    deque<long long> passe; vector<long long> futur; long long dernier = 0;
    long long empiles = 0, fusionnes = 0, oublies = 0; string ordre;
    while (cin >> ordre) {
        if (ordre == "AVANT") {
            long long g; cin >> g;
            if (g != 0 && g == dernier && !passe.empty()) { fusionnes++; continue; }
            dernier = g; passe.push_back(valeur); empiles++; futur.clear();
            while ((long long)passe.size() > prof) { passe.pop_front(); oublies++; }
        } else if (ordre == "POSER") { cin >> valeur; }
        else if (ordre == "FIN") dernier = 0;
        else if (ordre == "ANNULER") {
            if (passe.empty()) { cout << "ANNULER RIEN\n"; continue; }
            futur.push_back(valeur); valeur = passe.back(); passe.pop_back(); dernier = 0;
            cout << "ANNULER " << valeur << '\n';
        } else if (ordre == "REFAIRE") {
            if (futur.empty()) { cout << "REFAIRE RIEN\n"; continue; }
            passe.push_back(valeur); valeur = futur.back(); futur.pop_back(); dernier = 0;
            cout << "REFAIRE " << valeur << '\n';
        } else if (ordre == "VIDER") { passe.clear(); futur.clear(); dernier = 0; }
    }
    cout << "VALEUR " << valeur << "\nPASSES " << passe.size() << "\nFUTURS " << futur.size() << "\nEMPILES " << empiles
         << "\nFUSIONNES " << fusionnes << "\nOUBLIES " << oublies << '\n';
}
