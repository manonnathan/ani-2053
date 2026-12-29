// Exercice 6 — Le dossier
#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

static bool FinitPar(const string &s, const string &f) {
	return s.size() >= f.size() && s.compare(s.size() - f.size(), f.size(), f) == 0;
}

int main() {
	long long n = 0;
	string ligne;
	if (getline(cin, ligne)) { istringstream is(ligne); is >> n; }
	vector<string> chemins;
	map<string, long long> lignes;
	for (long long i = 0; i < n && getline(cin, ligne); i++) {
		// dernier mot = nombre de lignes, le reste = chemin
		size_t fin = ligne.find_last_not_of(" \t\r");
		if (fin == string::npos) { i--; continue; }
		ligne = ligne.substr(0, fin + 1);
		size_t sp = ligne.find_last_of(" \t");
		string chemin = ligne.substr(0, sp);
		chemin = chemin.substr(0, chemin.find_last_not_of(" \t") + 1);
		chemin = chemin.substr(chemin.find_first_not_of(" \t"));
		long long l = stoll(ligne.substr(sp + 1));
		chemins.push_back(chemin);
		lignes[chemin] = l;
	}
	long long m = 0;
	if (getline(cin, ligne)) { istringstream is(ligne); is >> m; }
	vector<string> besoins;
	for (long long i = 0; i < m && getline(cin, ligne); i++) {
		istringstream is(ligne);
		string b;
		if (!(is >> b)) { i--; continue; }
		besoins.push_back(b);
	}

	bool ok = true;
	// le programme
	string prog;
	for (auto &c : chemins)
		if (c.find('/') == string::npos && FinitPar(c, ".exe")) { prog = c; break; }
	if (prog.empty()) { cout << "PROGRAMME MANQUE\n"; ok = false; }
	else {
		string bas = prog;
		transform(bas.begin(), bas.end(), bas.begin(), [](unsigned char ch) { return (char)tolower(ch); });
		if (prog == "a.exe" || bas.find("debug") != string::npos) { cout << "PROGRAMME DOUTEUX " << prog << "\n"; ok = false; }
		else cout << "PROGRAMME OK " << prog << "\n";
	}
	// les besoins
	vector<string> absents;
	for (auto &b : besoins) if (!lignes.count(b)) absents.push_back(b);
	if (absents.empty()) cout << "BESOINS OK\n";
	else {
		ok = false;
		cout << "BESOINS MANQUE";
		for (auto &a : absents) cout << " " << a;
		cout << "\n";
	}
	// l'exemple
	bool exemple = false;
	for (auto &c : chemins) if (c.rfind("exemples/", 0) == 0 && c.size() > 9) exemple = true;
	cout << "EXEMPLE " << (exemple ? "OK" : "MANQUE") << "\n";
	if (!exemple) ok = false;
	// le mode d'emploi
	string mode = "MANQUE";
	if (lignes.count("LISEZMOI.txt") && lignes["LISEZMOI.txt"] > 0) mode = lignes["LISEZMOI.txt"] > 11 ? "TROP_LONG" : "OK";
	cout << "MODE_D_EMPLOI " << mode << "\n";
	if (mode != "OK") ok = false;
	for (string f : {"MANQUES", "CONTACT"}) {
		bool present = lignes.count(f + ".txt") && lignes[f + ".txt"] >= 1;
		cout << f << " " << (present ? "OK" : "MANQUE") << "\n";
		if (!present) ok = false;
	}
	// les sources
	vector<string> sources;
	for (auto &c : chemins) {
		bool src = FinitPar(c, ".cpp") || FinitPar(c, ".h") || FinitPar(c, ".hpp") || FinitPar(c, ".inl");
		size_t debut = 0;
		for (size_t p = c.find('/'); p != string::npos && !src; debut = p + 1, p = c.find('/', debut))
			if (c.substr(debut, p - debut) == "src") src = true;
		if (src) sources.push_back(c);
	}
	cout << "SOURCES " << sources.size() << "\n";
	cout << "A_RETIRER";
	if (sources.empty()) cout << " AUCUN";
	for (auto &s : sources) cout << " " << s;
	cout << "\n";
	if (!sources.empty()) ok = false;
	cout << "VERDICT " << (ok ? "LIVRABLE" : "A_REPRENDRE") << "\n";
	return 0;
}
