// petit_graphe.cpp — le plus petit graphe : un evenement, une addition, un affichage,
// construit avec le vrai coeur NKGraph, son plan execute par notre propre boucle.
#include "NKGraph/NkGraphDocument.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::graph;

// Valeur d'une entree d'etape : la sortie de l'etape source, sinon la valeur par defaut, sinon 0.
static float LireEntree(const NkNodeGraph &g, const NkEvalPlan &plan, const NkVector<float> &sorties,
						uint32 etape, const char *prise) {
	const NkNode *n = g.Find(plan.steps[etape].node);
	for (usize k = 0; k < plan.steps[etape].inputs.Size(); ++k) {
		const NkEvalInput &in = plan.steps[etape].inputs[k];
		if (n->sockets[(usize)in.dstSocket].name != NkString(prise)) continue;
		if (in.srcStep != NK_EVAL_NO_SOURCE) return sorties[in.srcStep];
		const NkGraphValue *d = g.SocketDefault(n->id, prise, NkSocketDir::NK_SocketDir_Input);
		return (d && d->IsSet() && !d->numbers.Empty()) ? d->numbers[0] : 0.0f;
	}
	return 0.0f;
}

static float Executer(bool avecConversion, bool bavard) {
	NkGraphDocument doc;
	const uint32 gi = doc.AddGraph("principal");
	doc.SetRoot(gi);
	NkNodeGraph &g = doc.GraphAt(gi);
	const NkTypeId reel = g.RegisterType("reel");
	const NkTypeId texte = g.RegisterType("texte");
	if (avecConversion) g.AllowConversion(reel, texte); // la correction : dire qu'un reel peut s'afficher

	const NkNodeId ev = g.AddNode("evenement");
	g.AddSocket(ev, "apres", reel, NkSocketDir::NK_SocketDir_Output, NkSocketFamily::NK_SocketFamily_Exec);

	const NkNodeId add = g.AddNode("addition");
	g.AddSocket(add, "A", reel, NkSocketDir::NK_SocketDir_Input);
	g.AddSocket(add, "B", reel, NkSocketDir::NK_SocketDir_Input);
	g.AddSocket(add, "resultat", reel, NkSocketDir::NK_SocketDir_Output);
	g.SetSocketDefault(add, "A", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 2.0f));
	g.SetSocketDefault(add, "B", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 3.0f));

	const NkNodeId aff = g.AddNode("afficher");
	g.AddSocket(aff, "avant", reel, NkSocketDir::NK_SocketDir_Input, NkSocketFamily::NK_SocketFamily_Exec);
	g.AddSocket(aff, "texte", texte, NkSocketDir::NK_SocketDir_Input);

	const NkLinkError l1 = g.Connect(ev, "apres", aff, "avant");
	const NkLinkError l2 = g.Connect(add, "resultat", aff, "texte");
	NkEvalPlan plan;
	const NkPlanError pe = doc.BuildPlan(plan);
	if (bavard) {
		std::printf("Connect apres -> avant : %s\n", NkLinkErrorName(l1));
		std::printf("Connect resultat -> texte : %s\n", NkLinkErrorName(l2));
		std::printf("BuildPlan : %s, %u etapes\n", NkPlanErrorName(pe), (unsigned)plan.steps.Size());
	}

	NkVector<float> sorties;
	sorties.Resize(plan.steps.Size());
	float affiche = 0.0f;
	for (uint32 s = 0; s < (uint32)plan.steps.Size(); ++s) {
		const NkNode *n = g.Find(plan.steps[s].node);
		sorties[s] = 0.0f;
		if (n->type == NkString("addition"))
			sorties[s] = LireEntree(g, plan, sorties, s, "A") + LireEntree(g, plan, sorties, s, "B");
		else if (n->type == NkString("afficher"))
			affiche = LireEntree(g, plan, sorties, s, "texte");
	}
	return affiche;
}

static float NoeudSeul() { // l'addition calculee seule, avec ses deux valeurs par defaut, par la meme boucle
	NkGraphDocument doc;
	const uint32 gi = doc.AddGraph("seul");
	doc.SetRoot(gi);
	NkNodeGraph &g = doc.GraphAt(gi);
	const NkTypeId reel = g.RegisterType("reel");
	const NkNodeId add = g.AddNode("addition");
	g.AddSocket(add, "A", reel, NkSocketDir::NK_SocketDir_Input);
	g.AddSocket(add, "B", reel, NkSocketDir::NK_SocketDir_Input);
	g.AddSocket(add, "resultat", reel, NkSocketDir::NK_SocketDir_Output);
	g.SetSocketDefault(add, "A", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 2.0f));
	g.SetSocketDefault(add, "B", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 3.0f));
	NkEvalPlan plan;
	doc.BuildPlan(plan);
	NkVector<float> sorties;
	sorties.Resize(plan.steps.Size());
	float r = 0.0f;
	for (uint32 s = 0; s < (uint32)plan.steps.Size(); ++s)
		r = sorties[s] = LireEntree(g, plan, sorties, s, "A") + LireEntree(g, plan, sorties, s, "B");
	return r;
}

int main(int argc, char **argv) {
	const bool corrige = argc > 1;
	if (!corrige) {
		std::printf("par le graphe : %g\n", (double)Executer(false, false));
		std::printf("le noeud seul : %g\n", (double)NoeudSeul());
		Executer(false, true);
	} else {
		Executer(true, true);
		std::printf("apres correction : %g\n", (double)Executer(true, false));
	}
	return 0;
}
