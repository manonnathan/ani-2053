// Exercice 1 — Les quatre questions, posées dans l'ordre, arrêtées à la première qui tranche.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string m; long long c[4] = {0, 0, 0, 0};
    cin >> m >> c[0] >> c[1] >> c[2] >> c[3];
    int n = 0; cin >> n;
    int chez = 0, dessous = 0; long long total = 0; vector<string> long_;
    for (int i = 0; i < n; i++) {
        string nom, a, l, e, t;
        cin >> nom >> m >> a >> m >> l >> m >> e >> m >> t;   // les quatre réponses sont toujours lues
        int q; bool enDessous;
        if (a == "NON") { q = 1; enDessous = false; }
        else if (l == "NON") { q = 2; enDessous = true; }
        else if (e == "ECHOUE") { q = 3; enDessous = true; }
        else { q = 4; enDessous = (t == "REPRODUIT"); }
        long long min = 0; for (int k = 0; k < q; k++) min += c[k];
        cout << nom << ' ' << (enDessous ? "EN_DESSOUS" : "CHEZ_VOUS") << ' ' << q << ' ' << min << '\n';
        if (enDessous) dessous++; else chez++;
        total += min;
        if (min > 60) long_.push_back(nom);
    }
    cout << "CHEZ_VOUS " << chez << "\nEN_DESSOUS " << dessous << "\nMINUTES " << total << "\nPLUS_D_UNE_HEURE";
    if (long_.empty()) cout << " AUCUN";
    for (auto &s : long_) cout << ' ' << s;
    cout << '\n';
}
