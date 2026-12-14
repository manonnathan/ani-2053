// Exercice 8 — La liste des manques d'un moteur, vue par qui veut faire un jeu avec.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    long long n = 0; cin >> n;
    const char *verdicts[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"};
    vector<string> groupes[4]; long long offerts = 0, dettes = 0, ecartes = 0;
    for (long long i = 0; i < n; i++) {
        string genre, nom; if (!(cin >> genre >> nom)) break;
        if (genre == "QUESTION") {
            string rep, val, cout_; cin >> rep >> val >> cout_;
            if (rep == "OUI") { offerts++; continue; }
            int v = (val == "FORTE" ? 0 : 2) + (cout_ == "FAIBLE" ? 0 : 1);
            groupes[v].push_back(nom);
        } else if (genre == "DETTE") dettes++;
        else ecartes++;   // REECRITURE, ENVIE, CHOIX
    }
    size_t manques = 0;
    for (int v = 0; v < 4; v++) { manques += groupes[v].size(); for (auto &s : groupes[v]) cout << s << ' ' << verdicts[v] << '\n'; }
    const char *liste = manques == 0 ? "VIDE" : (manques >= 3 && groupes[3].empty()) ? "SANS_REFUS" : "DECIDEE";
    cout << "OFFERTS " << offerts << "\nMANQUES " << manques << "\nDETTES " << dettes << "\nECARTES " << ecartes << "\nLISTE " << liste << '\n';
}
