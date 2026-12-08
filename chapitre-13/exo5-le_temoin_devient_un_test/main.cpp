// Exercice 5 — Le témoin devient un test : image attendue, pixel qui distingue, comparaison.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string m; int W = 0, H = 0; cin >> m >> W >> H;
    vector<vector<long long>> T(H, vector<long long>(W));
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) cin >> T[y][x];
    int k = 0; cin >> k; int aveugles = 0, echecs = 0;
    for (int t = 0; t < k; t++) {
        string nom, flip; cin >> nom >> flip;
        vector<vector<long long>> O(H, vector<long long>(W));
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) cin >> O[y][x];   // toujours lue
        const bool fx = flip.find('X') != string::npos, fy = flip.find('Y') != string::npos;
        auto attendu = [&](int x, int y) { return T[fy ? H - 1 - y : y][fx ? W - 1 - x : x]; };
        int px = -1, py = -1;
        for (int y = 0; y < H && px < 0; y++)
            for (int x = 0; x < W; x++) if (attendu(x, y) != T[y][x]) { px = x; py = y; break; }
        if (px < 0) { cout << nom << " AVEUGLE\n"; aveugles++; continue; }
        long long d = 0;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) if (O[y][x] != attendu(x, y)) d++;
        cout << nom << " PIXEL " << px << ' ' << py << " ATTENDU " << attendu(px, py);
        if (d == 0) cout << " OK\n"; else { cout << " ECHEC " << d << '\n'; echecs++; }
    }
    cout << "AVEUGLES " << aveugles << "\nECHECS " << echecs << '\n';
}
