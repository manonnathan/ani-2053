// Exercice 8 — La demi-page des manques
// Le texte est en UTF-8 : on décode chaque caractère pour savoir s'il est une lettre (accents compris).
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

// Lit un caractère UTF-8 à partir de s[i] ; rend son code et avance i.
static unsigned Suivant(const string &s, size_t &i) {
	unsigned char c = (unsigned char)s[i];
	int n = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 1;
	unsigned cp = n == 1 ? c : n == 2 ? (c & 0x1F) : n == 3 ? (c & 0x0F) : (c & 0x07);
	for (int k = 1; k < n && i + k < s.size(); k++) cp = (cp << 6) | ((unsigned char)s[i + k] & 0x3F);
	i += n;
	return cp;
}

static bool EstDuMot(unsigned cp) {
	if (cp < 0x80) return (cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || (cp >= '0' && cp <= '9');
	if (cp >= 0xC0 && cp <= 0x2AF) return cp != 0xD7 && cp != 0xF7; // lettres latines accentuées
	return cp >= 0x370 && cp < 0x2000;								  // autres alphabets ; ponctuation typographique exclue
}

static vector<string> Mots(const string &ligne) {
	vector<string> mots;
	string cur;
	for (size_t i = 0; i < ligne.size();) {
		size_t d = i;
		unsigned cp = Suivant(ligne, i);
		if (EstDuMot(cp)) {
			if (cp >= 'A' && cp <= 'Z') cur += (char)(cp - 'A' + 'a');
			else cur += ligne.substr(d, i - d);
		} else if (!cur.empty()) { mots.push_back(cur); cur.clear(); }
	}
	if (!cur.empty()) mots.push_back(cur);
	return mots;
}

int main() {
	const set<string> excuses{"désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"};
	const set<string> promesses{"bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"};
	const set<string> jargon{"texture", "sérialiser", "sérialisation", "importer", "instance",
							 "compiler", "pointeur", "mémoire", "bibliothèque", "shader"};
	string ligne;
	int n = 0, ex = 0, pr = 0, ja = 0;
	while (getline(cin, ligne)) {
		if (ligne.find_first_not_of(" \t\r\v\f") == string::npos) continue; // vide ou faite d'espaces
		n++;
		bool e = false, p = false, j = false;
		for (auto &m : Mots(ligne)) {
			if (excuses.count(m)) e = true;
			if (promesses.count(m)) p = true;
			if (m.size() == 4 && m[0] == '2' && m[1] == '0' && isdigit((unsigned char)m[2]) && isdigit((unsigned char)m[3])) p = true;
			if (jargon.count(m)) j = true;
		}
		cout << n;
		if (!e && !p && !j) cout << " OK";
		if (e) { cout << " EXCUSE"; ex++; }
		if (p) { cout << " PROMESSE"; pr++; }
		if (j) { cout << " JARGON"; ja++; }
		cout << "\n";
	}
	const bool tropLong = n > 20;
	cout << "LIGNES " << n << "\nEXCUSES " << ex << "\nPROMESSES " << pr << "\nJARGONS " << ja << "\n";
	cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << "\n";
	cout << "VERDICT " << (n == 0 ? "VIDE" : (ex + pr + ja == 0 && !tropLong) ? "HONNETE" : "A_RECRIRE") << "\n";
	return 0;
}
