// Exercice 4 — Les trois causes : format, exportateur, chargeur, dans cet ordre.
#include <iostream>
#include <string>
using namespace std;
int main() {
    long long n = 0; cin >> n;
    long long cFormat = 0, cExport = 0, cCharg = 0, cInexp = 0, cVerif = 0, questions = 0;
    const char *causes[3] = {"FORMAT", "EXPORTATEUR", "CHARGEUR"};
    const char *actions[3] = {"CHANGER_DE_FORMAT", "PARLER_A_L_ARTISTE", "CORRIGER_LE_CHARGEUR"};
    const char *verifs[3] = {"LIRE_LA_NORME", "OUVRIR_LES_OCTETS", "LIRE_LE_CHARGEUR"};
    for (long long i = 0; i < n; i++) {
        string p, r[3]; if (!(cin >> p >> r[0] >> r[1] >> r[2])) break;
        int q = 0; string cause = "INEXPLIQUE", action = "CHERCHER_AILLEURS";
        for (int k = 0; k < 3; k++) {
            q = k + 1;
            if (r[k] == "OUI") continue;
            if (r[k] == "NON") { cause = causes[k]; action = actions[k]; }
            else { cause = "A_VERIFIER"; action = verifs[k]; }
            break;
        }
        if (cause == "FORMAT") cFormat++; else if (cause == "EXPORTATEUR") cExport++;
        else if (cause == "CHARGEUR") cCharg++; else if (cause == "INEXPLIQUE") cInexp++; else cVerif++;
        questions += q;
        cout << p << ' ' << cause << ' ' << action << ' ' << q << '\n';
    }
    cout << "FORMAT " << cFormat << "\nEXPORTATEUR " << cExport << "\nCHARGEUR " << cCharg << "\nINEXPLIQUE " << cInexp
         << "\nA_VERIFIER " << cVerif << "\nQUESTIONS " << questions << "\nCHARGEUR_HORS_DE_CAUSE " << cFormat + cExport << '\n';
}
