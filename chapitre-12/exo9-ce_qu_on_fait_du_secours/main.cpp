// Exercice 9 — Ce qu'on fait du secours au démarrage.
#include <iostream>
#include <sstream>
#include <string>
#include <cstdio>
using namespace std;
int main() {
    string ligne; int proposes = 0, effaces = 0, lecture = 0;
    while (getline(cin, ligne)) {
        istringstream is(ligne); string nom, m, d, b, v;
        if (!(is >> nom >> m >> d >> m >> b >> m >> v)) continue;
        string action;
        if (v == "PRIS") { action = "LECTURE_SEULE"; lecture++; }
        else if (b == "-") action = d == "-" ? "PLANCHE_VIDE" : "OUVRIR_DOCUMENT";
        else if (d == "-") { action = "PROPOSER SANS_NOM"; proposes++; }
        else {
            long long dd = stoll(d), bb = stoll(b);
            if (bb <= dd) { action = "EFFACER_SECOURS"; effaces++; }
            else { long long x = bb - dd; char buf[48]; snprintf(buf, sizeof buf, "PROPOSER %lld:%02lld", x / 60, x % 60); action = buf; proposes++; }
        }
        cout << nom << ' ' << action << '\n';
    }
    cout << "PROPOSES " << proposes << "\nEFFACES " << effaces << "\nLECTURE_SEULE " << lecture << '\n';
}
