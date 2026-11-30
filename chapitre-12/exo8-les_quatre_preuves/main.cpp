// Exercice 8 — Les quatre preuves, de la moins chère à la plus chère.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string m; long long avant = 0, apres = 0, total = 0, echecs = 0; int h = 0, w = 0;
    cin >> m >> avant >> apres >> m >> total >> echecs >> m >> h >> w;
    vector<string> A(h), B(h);
    for (int i = 0; i < h; i++) cin >> A[i];
    for (int i = 0; i < h; i++) cin >> B[i];
    string usage; cin >> m >> usage;
    const char *noms[4] = {"COMPILATION", "TESTS", "CAPTURES", "USAGE"};
    const long long couts[4] = {30, 60, 180, 600};
    long long cout_ = 0; int tombee = 0;
    for (int k = 0; k < 4; k++) {
        cout << k + 1 << ' ' << noms[k] << ' ';
        if (tombee) { cout << "NON_JOUEE\n"; continue; }
        cout_ += couts[k]; string r; bool ok = true;
        if (k == 0) { if (apres <= avant) r = "OK"; else { ok = false; r = "ECHEC +" + to_string(apres - avant); } }
        else if (k == 1) {
            if (total == 0) { ok = false; r = "ECHEC AUCUN_TEST"; }
            else if (echecs > 0) { ok = false; r = "ECHEC " + to_string(echecs); }
            else r = "OK " + to_string(total);
        } else if (k == 2) {
            long long d = 0; int l0 = 0, c0 = 0;
            for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) {
                char a = j < (int)A[i].size() ? A[i][j] : 0, b = j < (int)B[i].size() ? B[i][j] : 0;
                if (a != b) { if (!d) { l0 = i + 1; c0 = j + 1; } d++; }
            }
            if (!d) r = "OK"; else { ok = false; r = "ECHEC " + to_string(d) + " " + to_string(l0) + " " + to_string(c0); }
        } else { if (usage == "RAS") r = "OK"; else { ok = false; r = "ECHEC"; } }
        cout << r << '\n';
        if (!ok) tombee = k + 1;
    }
    cout << "COUT " << cout_ << '\n';
    if (tombee) cout << "VERDICT CASSE " << tombee << '\n'; else cout << "VERDICT RIEN_CASSE\n";
}
