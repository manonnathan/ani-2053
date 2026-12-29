// Exercice 1 — La mesure du terrain
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

int main() {
	long long n = 0;
	if (!(cin >> n)) n = 0;
	vector<string> nom(n), lieu(n);
	vector<long long> lignes(n);
	map<string, int> idx;
	for (long long i = 0; i < n; i++) {
		cin >> nom[i] >> lieu[i] >> lignes[i];
		idx[nom[i]] = (int)i;
	}
	long long m = 0;
	if (!(cin >> m)) m = 0;
	vector<vector<int>> inclut(n);
	vector<bool> estInclus(n, false);
	for (long long k = 0; k < m; k++) {
		string a, b;
		cin >> a >> b;
		int ia = idx[a], ib = idx[b];
		inclut[ia].push_back(ib);
		estInclus[ib] = true;
	}
	long long total = 0, entrees = 0;
	for (long long i = 0; i < n; i++) total += lignes[i];
	int meilleur = -1;
	long long meilleurAvec = -1;
	for (long long i = 0; i < n; i++) {
		if (estInclus[i]) continue;
		vector<bool> vu(n, false);
		vector<int> pile{(int)i};
		vu[i] = true;
		long long avec = 0;
		while (!pile.empty()) { // parcours qui retient ce qu'il a vu : boucles et doubles chemins comptés une fois
			int f = pile.back();
			pile.pop_back();
			avec += lignes[f];
			for (int g : inclut[f])
				if (!vu[g]) { vu[g] = true; pile.push_back(g); }
		}
		cout << nom[i] << " SEUL " << lignes[i] << " AVEC " << avec << "\n";
		entrees += lignes[i];
		if (avec > meilleurAvec) { meilleurAvec = avec; meilleur = (int)i; }
	}
	vector<string> ordreLieux;
	map<string, long long> parLieu;
	for (long long i = 0; i < n; i++) {
		if (!parLieu.count(lieu[i])) { ordreLieux.push_back(lieu[i]); parLieu[lieu[i]] = 0; }
		parLieu[lieu[i]] += lignes[i];
	}
	for (auto &l : ordreLieux) cout << "LIEU " << l << " " << parLieu[l] << "\n";
	cout << "TOTAL " << total << "\n";
	cout << "ENTREES " << entrees << "\n";
	cout << "CACHEES " << total - entrees << "\n";
	cout << "COMMENCER_PAR " << (meilleur < 0 ? string("AUCUN") : nom[meilleur]) << "\n";
	long long part = (meilleur < 0 || total == 0) ? 0 : 100 * meilleurAvec / total;
	cout << "PART " << part << "\n";
	return 0;
}
