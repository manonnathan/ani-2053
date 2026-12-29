// Exercice 5 — La liaison impossible
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Lien { string a, sortie, b, entree; bool fautif; };

int main() {
	string politique, ligne;
	getline(cin, politique);
	{ istringstream is(politique); is >> politique; }
	vector<string> noeuds;
	set<string> declares;
	map<string, map<string, string>> entrees, sorties; // noeud -> prise -> type
	set<pair<string, string>> conversions;
	vector<Lien> liens;
	while (getline(cin, ligne)) {
		istringstream is(ligne);
		string mot;
		if (!(is >> mot)) continue;
		if (mot == "NOEUD") {
			string n; is >> n;
			if (!declares.count(n)) { declares.insert(n); noeuds.push_back(n); }
		} else if (mot == "ENTREE" || mot == "SORTIE") {
			string n, p, t; is >> n >> p >> t;
			(mot == "ENTREE" ? entrees : sorties)[n][p] = t;
		} else if (mot == "CONVERSION") {
			string de, vers; is >> de >> vers;
			conversions.insert({de, vers});
		} else if (mot == "LIER") {
			string a, s, b, e; is >> a >> s >> b >> e;
			string res;
			cout << "LIER " << a << " " << s << " " << b << " " << e << " ";
			if (!declares.count(a) || !declares.count(b)) res = "REFUSE NOEUD_INCONNU";
			else if (a == b) res = "REFUSE MEME_NOEUD";
			else if (!sorties[a].count(s) || !entrees[b].count(e)) {
				res = (entrees[a].count(s) || sorties[b].count(e)) ? "REFUSE SENS" : "REFUSE PRISE_INCONNUE";
			} else {
				const string &ts = sorties[a][s], &te = entrees[b][e];
				const bool faute = !(ts == te || conversions.count({ts, te}));
				if (faute && politique == "EMPECHER") res = "REFUSE TYPE";
				else {
					// existe-t-il un chemin de liens de b jusqu'à a ?
					set<string> vu{b};
					vector<string> pile{b};
					bool boucle = false;
					while (!pile.empty() && !boucle) {
						string x = pile.back(); pile.pop_back();
						if (x == a) { boucle = true; break; }
						for (auto &l : liens)
							if (l.a == x && !vu.count(l.b)) { vu.insert(l.b); pile.push_back(l.b); }
					}
					if (boucle) res = "REFUSE BOUCLE";
					else {
						bool remplace = false;
						for (size_t i = 0; i < liens.size(); i++)
							if (liens[i].b == b && liens[i].entree == e) { liens.erase(liens.begin() + i); remplace = true; break; }
						liens.push_back({a, s, b, e, faute});
						res = (faute && politique == "SIGNALER") ? "ROUGE" : "ACCEPTE";
						if (remplace) res += " REMPLACE";
					}
				}
			}
			cout << res << "\n";
		}
	}
	int fautifs = 0;
	for (auto &l : liens) if (l.fautif) fautifs++;
	cout << "LIENS " << liens.size() << "\n";
	cout << "FAUTIFS " << fautifs << "\n";
	cout << "SIGNALES " << (politique == "SIGNALER" ? fautifs : 0) << "\n";
	cout << "ORDRE";
	if (noeuds.empty()) cout << " AUCUN";
	set<string> ecrits;
	while (ecrits.size() < noeuds.size()) {
		bool progres = false;
		for (auto &n : noeuds) {
			if (ecrits.count(n)) continue;
			bool pret = true;
			for (auto &l : liens) if (l.b == n && !ecrits.count(l.a)) { pret = false; break; }
			if (pret) { ecrits.insert(n); cout << " " << n; progres = true; }
		}
		if (!progres) break; // ne peut arriver : les boucles sont refusées
	}
	cout << "\n";
	cout << "EXECUTION " << (fautifs > 0 ? "ECHEC" : "OK") << "\n";
	return 0;
}
