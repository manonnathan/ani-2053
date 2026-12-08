// Exercice 10 — Le contournement honnête : descendre, chercher ou contourner, et juger le contournement.
#include <iostream>
#include <sstream>
#include <string>
#include <map>
using namespace std;
int main() {
    string ln; int n = 0;
    if (getline(cin, ln)) n = stoi(ln);
    int desc = 0, cont = 0, cher = 0, hon = 0;
    for (int i = 0; i < n && getline(cin, ln); i++) {
        istringstream is(ln); string nom, cle, val; is >> nom;
        map<string, string> v; while (is >> cle >> val) v[cle] = val;
        string dec;
        if (v["DROIT"] == "NON") dec = "CONTOURNER";
        else if (v["TEMOIN"] == "NON") dec = "CHERCHER";
        else if (stoll(v["CORRECTION"]) > stoll(v["LIVRAISON"])) dec = "CONTOURNER_ET_TICKET";
        else dec = "DESCENDRE";
        cout << nom << ' ' << dec;
        if (dec == "CONTOURNER" || dec == "CONTOURNER_ET_TICKET") {
            cont++;
            string q;
            if (v["COMMENTAIRE"] != "OUI") q = "SILENCIEUX";
            else if (stoll(v["FICHIERS"]) > 1 || v["REVERSIBLE"] != "OUI") q = "DEUXIEME_COUCHE";
            else if (v["RETRAIT"] != "OUI") q = "SANS_RETRAIT";
            else { q = "HONNETE"; hon++; }
            cout << ' ' << q;
        } else if (dec == "DESCENDRE") desc++;
        else cher++;
        if (v["GENRE"] == "CONCEPTION" && dec != "CHERCHER") cout << " ANNONCER";
        cout << '\n';
    }
    cout << "DESCENDRE " << desc << "\nCONTOURNER " << cont << "\nCHERCHER " << cher << "\nHONNETES " << hon << '\n';
}
