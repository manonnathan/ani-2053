// Exercice 9 — La machine vierge
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

int main() {
	vector<pair<string, string>> besoins; // (fichier, moment), dans l'ordre des demandes
	set<string> dossier;
	vector<string> seance;
	string ligne;
	while (getline(cin, ligne)) {
		istringstream is(ligne);
		string mot;
		if (!(is >> mot)) continue;
		if (mot == "BESOIN") { string nom, moment; is >> nom >> moment; besoins.push_back({nom, moment}); }
		else if (mot == "LIVRE") { string nom; is >> nom; dossier.insert(nom); }
		else if (mot == "SEANCE") { string a; while (is >> a) seance.push_back(a); }
	}
	vector<string> moments{"LANCEMENT"};
	for (auto &a : seance) moments.push_back(a);

	int essais = 0, ajoutes = 0;
	while (true) {
		essais++;
		string momentManque, fichierManque;
		for (auto &mo : moments) {
			for (auto &b : besoins)
				if (b.second == mo && !dossier.count(b.first)) { momentManque = mo; fichierManque = b.first; break; }
			if (!fichierManque.empty()) break;
		}
		if (fichierManque.empty()) { cout << "ESSAI " << essais << " OK\n"; break; }
		cout << "ESSAI " << essais << " " << momentManque << " MANQUE " << fichierManque << "\n";
		dossier.insert(fichierManque); // on l'ajoute, et l'on recommence depuis le lancement
		ajoutes++;
	}
	set<string> essayes(moments.begin(), moments.end());
	vector<string> risques;
	set<string> cites;
	for (auto &b : besoins)
		if (!essayes.count(b.second) && !dossier.count(b.first) && !cites.count(b.first)) {
			cites.insert(b.first);
			risques.push_back(b.first);
		}
	cout << "ESSAIS " << essais << "\nAJOUTES " << ajoutes << "\nRISQUES";
	if (risques.empty()) cout << " AUCUN";
	for (auto &r : risques) cout << " " << r;
	cout << "\n";
	return 0;
}
