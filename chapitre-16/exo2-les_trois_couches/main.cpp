// Exercice 2 — Les trois couches
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Ligne { string genre, a, b; };

int main() {
	map<string, int> couche;
	vector<Ligne> aJuger;
	string ligne;
	while (getline(cin, ligne)) { // tout lire d'abord : une déclaration peut venir après
		istringstream is(ligne);
		string mot, a, b;
		if (!(is >> mot)) continue;
		if (mot == "COMPOSANT") { int c; is >> a >> c; couche[a] = c; }
		else if (mot == "UTILISE" || mot == "TESTE") { is >> a >> b; aJuger.push_back({mot, a, b}); }
	}
	int montees = 0, garde = 0, inconnus = 0;
	vector<string> aRevoir;
	set<string> dejaCite;
	for (auto &l : aJuger) {
		string verdict;
		if (l.genre == "UTILISE") {
			if (!couche.count(l.a) || !couche.count(l.b)) verdict = "INCONNU";
			else if (couche[l.a] < couche[l.b]) verdict = "MONTEE";
			else verdict = "OK";
		} else {
			if (!couche.count(l.a)) verdict = "INCONNU";
			else if (couche[l.a] == 1 || couche[l.a] == 2) verdict = "GARDE_FOU";
			else verdict = "OK";
		}
		cout << l.genre << " " << l.a << " " << l.b << " " << verdict << "\n";
		if (verdict == "INCONNU") inconnus++;
		if (verdict == "MONTEE") montees++;
		if (verdict == "GARDE_FOU") garde++;
		if ((verdict == "MONTEE" || verdict == "GARDE_FOU") && !dejaCite.count(l.a)) {
			dejaCite.insert(l.a);
			aRevoir.push_back(l.a);
		}
	}
	int c[4] = {0, 0, 0, 0};
	for (auto &p : couche) if (p.second >= 1 && p.second <= 3) c[p.second]++;
	cout << "COUCHE1 " << c[1] << "\nCOUCHE2 " << c[2] << "\nCOUCHE3 " << c[3] << "\n";
	cout << "MONTEES " << montees << "\nGARDE_FOU " << garde << "\nINCONNUS " << inconnus << "\n";
	cout << "A_REVOIR";
	if (aRevoir.empty()) cout << " AUCUN";
	for (auto &s : aRevoir) cout << " " << s;
	cout << "\n";
	return 0;
}
