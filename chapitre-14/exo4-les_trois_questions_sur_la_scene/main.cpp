// Exercice 4 — Les trois questions sur un en-tête : que possède-t-il, qui l'appelle, que promet-il.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
using namespace std;
int main() {
    vector<string> membres, promesses; set<string> vusM, vusP, appelants, applis;
    bool moteur = false; long long corps = 0; string ligne;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string genre, nom; if (!(is >> genre >> nom)) continue;
        if (genre == "MEMBRE") { if (vusM.insert(nom).second) membres.push_back(nom); }
        else if (genre == "METHODE") { string acces; is >> acces; if (acces == "PUBLIQUE" && vusP.insert(nom).second) promesses.push_back(nom); }
        else if (genre == "CORPS") { long long l = 0; is >> l; corps += l; }
        else if (genre == "APPEL") {
            appelants.insert(nom);
            if (nom.rfind("Engine/", 0) == 0 || nom.rfind("Kernel/", 0) == 0) moteur = true;
            else if (nom.rfind("Applications/", 0) == 0) {
                string reste = nom.substr(13); applis.insert(reste.substr(0, reste.find('/')));
            }
        }
    }
    string par;
    if (appelants.empty()) par = "PERSONNE";
    else if (moteur) par = "MOTEUR";
    else if (applis.size() == 1) par = "UNE_APPLICATION " + *applis.begin();
    else par = "APPLICATIONS " + to_string(applis.size());
    cout << "POSSEDE " << membres.size(); for (auto &m : membres) cout << ' ' << m;
    cout << "\nAPPELE_PAR " << par << "\nAPPELANTS " << appelants.size() << "\nPROMET " << promesses.size();
    for (auto &p : promesses) cout << ' ' << p;
    cout << "\nCORPS_EVITES " << corps << "\nVERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << '\n';
}
