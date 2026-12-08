// Exercice 6 — Ce que le défaut autorisait : avant et après la correction d'une caméra morte.
#include <iostream>
#include <string>
using namespace std;
int main() {
    string m; long long W, H, cx, cy, z; cin >> m >> W >> H >> m >> cx >> cy >> m >> z;
    auto Px = [&](long long x) { return (x - cx) * z + W / 2; };
    auto Py = [&](long long y) { return (y - cy) * z + H / 2; };
    int n = 0; cin >> n; int rep = 0, cas = 0, intact = 0;
    for (int i = 0; i < n; i++) {
        string nom, g; long long x, y; cin >> nom >> g >> x >> y;
        long long dx, dy, wx, wy;                    // donné au moteur, voulu
        if (g == "MONDE") { dx = x; dy = y; wx = Px(x); wy = Py(y); }
        else if (g == "MAIN") { dx = Px(x); dy = Py(y); wx = dx; wy = dy; }
        else { dx = x; dy = y; wx = x; wy = y; }
        const long long ax = dx, ay = dy, bx = Px(dx), by = Py(dy);
        const bool avant = (ax == wx && ay == wy), apres = (bx == wx && by == wy);
        string st;
        if (avant && apres) { st = "INTACT"; intact++; }
        else if (!avant && apres) { st = "REPARE"; rep++; }
        else if (avant && !apres) { st = "CASSE"; cas++; }
        else { st = "INTACT"; intact++; }  // faux avant et après : non prévu par la règle, rien ne change d'état
        cout << nom << " AVANT " << ax << ' ' << ay << " APRES " << bx << ' ' << by << ' ' << st << '\n';
    }
    cout << "REPARES " << rep << "\nCASSES " << cas << "\nINTACTS " << intact << '\n';
}
