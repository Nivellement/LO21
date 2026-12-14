#include <iostream>
#include "manager.h"

namespace Codex {

	// Points rapportes par un objectif sur un plateau
	static size_t pointsObjectif(const CarteObjectif& o, const Plateau& p) {
		return static_cast<size_t>(o.getPoints()) * o.getConditionScore()->calculer(p);//Oui j'invente les méthodes, c'estt à vous de les rendres fonctionnel
	}


	Manager::Manager(const std::vector<std::string>& noms)
		: nomsJoueurs(noms), piocheRessource(nullptr), piocheObjectif(nullptr),
		  piocheDorure(nullptr), piocheDepart(nullptr),
		  joueurCourant(0), tour(1), finDeclenchee(false), dernierTour(0)
	{
		if (noms.size() < 1 || noms.size() > 4)
			throw ManagerException("Il faut entre 1 et 4 joueurs");

		std::vector<CarteRessource*> ressources;
		for (size_t k = 0; k < jeu.getNbCartesRessource(); k++)
			ressources.push_back(const_cast<CarteRessource*>(jeu.getCarteRessource(k)));
		piocheRessource = new PiocheRessource(ressources.data(), ressources.size());

		std::vector<CarteObjectif*> objectifs;
		for (size_t k = 0; k < jeu.getNbCartesObjectif(); k++)
			objectifs.push_back(const_cast<CarteObjectif*>(jeu.getCarteObjectif(k)));
		piocheObjectif = new PiocheObjectif(objectifs.data(), objectifs.size());

		std::vector<CarteDorure*> dorures;
		for (size_t k = 0; k < jeu.getNbCartesDorure(); k++)
			dorures.push_back(const_cast<CarteDorure*>(jeu.getCarteDorure(k)));
		piocheDorure = new PiocheDorure(dorures.data(), dorures.size());

		std::vector<CarteDepart*> departs;
		for (size_t k = 0; k < jeu.getNbCartesDepart(); k++)
			departs.push_back(const_cast<CarteDepart*>(jeu.getCarteDepart(k)));
		piocheDepart = new PiocheDepart(departs.data(), departs.size());
	}

	Manager::~Manager() {
		for (size_t k = 0; k < joueurs.size(); k++)
			delete joueurs[k];
		delete piocheRessource;
		delete piocheObjectif;
		delete piocheDorure;
		delete piocheDepart;//Chacun de ces éléments utilisent des pointeurs je crois
	}


	//Mise en place
	void Manager::distribuer() {
		creerJoueurs();
		distribuerMains();
		initialiserCartesVisibles();
		distribuerObjectifs();

		joueurCourant = 0;
		tour = 1;
		finDeclenchee = false;
		dernierTour = 0;
	}

	void Manager::creerJoueurs() {
		for (size_t k = 0; k < nomsJoueurs.size(); k++) {
			const CarteDepart& depart = piocheDepart->piocher();
			Face f = choisirFaceDepart(nomsJoueurs[k], depart);
			joueurs.push_back(new Joueur(nomsJoueurs[k], depart, f));
		}
	}

	void Manager::distribuerMains() {
		for (size_t k = 0; k < joueurs.size(); k++) {
			joueurs[k]->ajouterCarteMain(piocheRessource->piocher());
			joueurs[k]->ajouterCarteMain(piocheRessource->piocher());
			joueurs[k]->ajouterCarteMain(piocheDorure->piocher());
		}
	}

	void Manager::initialiserCartesVisibles() {
		for (int k = 0; k < 2; k++) {
			cartesRessourceVisibles.push_back(&piocheRessource->piocher());
			cartesDorureVisibles.push_back(&piocheDorure->piocher());
		}
	}

	void Manager::distribuerObjectifs() {
		// 2 objectifs communs
		objectifsCommuns.push_back(&piocheObjectif->piocher());
		objectifsCommuns.push_back(&piocheObjectif->piocher());

		// Chaque joueur en pioche 2 et en garde 1
		for (size_t k = 0; k < joueurs.size(); k++) {
			const CarteObjectif& a = piocheObjectif->piocher();
			const CarteObjectif& b = piocheObjectif->piocher();
			joueurs[k]->setObjectifSecret(choisirObjectifSecret(joueurs[k]->getNom(), a, b));
		}
	}


	//Deroulement
	void Manager::jouerPartie() {
		distribuer();
		while (!verifierFinPartie())
			jouerTour();
		calculerScoresFinaux();
	}

	bool Manager::verifierFinPartie() const {
		// La partie s'arrete quand le dernier tour a ete joue en entier
		return finDeclenchee && tour > dernierTour;
	}

	// Points rapportes par un objectif sur un plateau :
	// points de la carte x nombre de fois ou l'ensemble de ressources de la condition est present
	static size_t pointsObjectif(const CarteObjectif& o, const Plateau& p) {
		const ConditionScore* cond = o.getConditionScore();
		if (cond == nullptr || cond->getRessources().empty())
			return 0;

		const std::vector<RessourceType>& base = cond->getRessources();
		std::vector<RessourceType> requis = base;
		size_t nbFois = 0;
		while (p.verifConditionRessource(requis)) {// on exige 1 ensemble de plus a chaque tour
			nbFois++;
			requis.insert(requis.end(), base.begin(), base.end());
		}
		return static_cast<size_t>(o.getPoints()) * nbFois;
	}

	size_t Manager::calculerScoreFin(const Joueur& j, bool avecObjectifSecret) const {
		const Plateau& p = j.getPlateau();
		size_t total = j.getScore();

		for (size_t o = 0; o < objectifsCommuns.size(); o++)
			total += pointsObjectif(*objectifsCommuns[o], p);

		if (avecObjectifSecret) {
			try {
				total += pointsObjectif(j.getObjectifSecret(), p);
			}
			catch (JoueurException&) {
				// le joueur n'a pas d'objectif secret : on ne compte que les objectifs communs
			}
		}
		return total;
	}

	void Manager::calculerScoresFinaux() {
		for (size_t k = 0; k < joueurs.size(); k++) {
			const size_t scoreFinal = calculerScoreFin(*joueurs[k], true);
			joueurs[k]->ajouterPoints(scoreFinal - joueurs[k]->getScore());
		}
	}

	std::vector<const Joueur*> Manager::getGagnants() const {
		size_t max = 0;
		for (size_t k = 0; k < joueurs.size(); k++)
			if (joueurs[k]->getScore() > max)
				max = joueurs[k]->getScore();

		std::vector<const Joueur*> gagnants;
		for (size_t k = 0; k < joueurs.size(); k++)
			if (joueurs[k]->getScore() == max)
				gagnants.push_back(joueurs[k]);
		return gagnants;
	}


	//Tour d'un joueur
	void Manager::jouerTourJoueur(Joueur& j) {
		// 1) Poser une carte
		Coup c = choisirCoup(j);
		while (!coupValide(j, c)) {
			std::cout << "Coup invalide, recommence.\n";
			c = choisirCoup(j);
		}
		appliquerCoup(j, c);

		// 2) Piocher une carte (s'il reste quelque chose a piocher)
		if (piochesEpuisees() && cartesRessourceVisibles.empty() && cartesDorureVisibles.empty())
			return;

		ChoixPioche choix = choisirPioche(j);
		while (!sourceDisponible(choix)) {
			std::cout << "Impossible de piocher ici, recommence.\n";
			choix = choisirPioche(j);
		}
		j.ajouterCarteMain(piocherCarte(choix));
	}

	bool Manager::coupValide(const Joueur& j, const Coup& c) const {
		if (c.indiceMain >= j.getNbCartesMain())
			return false;

		const CartePlacement& carte = j.getCarteMain(c.indiceMain);

		try {
			return j.getPlateau().peutAjouterCarte(carte, c.face, c.i, c.j);
		}
		catch (CarteException&) {
			return false;// position hors du plateau
		}
	}

	void Manager::appliquerCoup(Joueur& j, const Coup& c) {
		const CartePlacement& carte = j.getCarteMain(c.indiceMain);

		j.getPlateau().ajouterCarte(carte, c.face, c.i, c.j);

		// Une carte posee sur son verso ne rapporte pas de points
		if (c.face == Face::Recto)
			j.ajouterPoints(carte.getPoints());

		j.retirerCarteMain(c.indiceMain);
	}

	bool Manager::sourceDisponible(const ChoixPioche& choix) const {
		switch (choix.source) {
		case SourcePioche::CacheeRessource:  return !piocheRessource->estVide();
		case SourcePioche::CacheeDorure:     return !piocheDorure->estVide();
		case SourcePioche::VisibleRessource: return choix.indice < cartesRessourceVisibles.size();
		case SourcePioche::VisibleDorure:    return choix.indice < cartesDorureVisibles.size();
		}
		return false;
	}

	const CartePlacement& Manager::piocherCarte(const ChoixPioche& choix) {
		if (!sourceDisponible(choix))
			throw ManagerException("Impossible de piocher a cet endroit");

		if (choix.source == SourcePioche::CacheeRessource)
			return piocheRessource->piocher();

		if (choix.source == SourcePioche::CacheeDorure)
			return piocheDorure->piocher();

		if (choix.source == SourcePioche::VisibleRessource) {
			const CarteRessource* c = cartesRessourceVisibles[choix.indice];
			// On remplace par une carte cachee du meme type (si la pioche n'est pas vide)
			if (!piocheRessource->estVide())
				cartesRessourceVisibles[choix.indice] = &piocheRessource->piocher();
			else
				cartesRessourceVisibles.erase(cartesRessourceVisibles.begin() + choix.indice);
			return *c;
		}

		// SourcePioche::VisibleDorure
		const CarteDorure* c = cartesDorureVisibles[choix.indice];
		if (!piocheDorure->estVide())
			cartesDorureVisibles[choix.indice] = &piocheDorure->piocher();
		else
			cartesDorureVisibles.erase(cartesDorureVisibles.begin() + choix.indice);
		return *c;
	}


	//Decisions du joueur (version console)

	Face Manager::choisirFaceDepart(const std::string& nom, const CarteDepart& carte) const {
		std::cout << nom << ", voici ta carte de depart :\n" << carte << "\n";
		std::cout << "Face (0 = recto, 1 = verso) : ";
		int r;
		std::cin >> r;
		if (r == 1)
			return Face::Verso;
		return Face::Recto;
	}

	const CarteObjectif& Manager::choisirObjectifSecret(const std::string& nom, const CarteObjectif& a, const CarteObjectif& b) const {
		std::cout << nom << ", choisis ton objectif secret :\n";
		std::cout << "0 :\n" << a << "\n1 :\n" << b << "\n";
		std::cout << "Choix : ";
		int r;
		std::cin >> r;
		if (r == 1)
			return b;
		return a;
	}

	Coup Manager::choisirCoup(const Joueur& j) const {
		std::cout << "\n--- Tour de " << j.getNom() << " (score : " << j.getScore() << ") ---\n";
		for (size_t k = 0; k < j.getNbCartesMain(); k++)
			std::cout << k << " :\n" << j.getCarteMain(k) << "\n";

		Coup c;
		std::cout << "Indice de la carte a poser : ";
		std::cin >> c.indiceMain;
		std::cout << "Position sur le plateau (i j) : ";
		std::cin >> c.i >> c.j;
		std::cout << "Face (0 = recto, 1 = verso) : ";
		int f;
		std::cin >> f;
		if (f == 1)
			c.face = Face::Verso;
		else
			c.face = Face::Recto;
		return c;
	}

	ChoixPioche Manager::choisirPioche(const Joueur& j) const {
		std::cout << j.getNom() << ", ou veux-tu piocher ?\n";
		std::cout << "0 = ressource cachee, 1 = dorure cachee, 2 = ressource visible, 3 = dorure visible : ";
		int s;
		std::cin >> s;

		ChoixPioche choix;
		choix.indice = 0;
		if (s == 1)
			choix.source = SourcePioche::CacheeDorure;
		else if (s == 2)
			choix.source = SourcePioche::VisibleRessource;
		else if (s == 3)
			choix.source = SourcePioche::VisibleDorure;
		else
			choix.source = SourcePioche::CacheeRessource;

		if (s == 2 || s == 3) {
			std::cout << "Quelle carte visible (0 ou 1) : ";
			std::cin >> choix.indice;
		}
		return choix;
	}


	//Avancement de la partie
	void Manager::passerAuJoueurSuivant() {
		joueurCourant++;
		if (joueurCourant >= joueurs.size()) {
			joueurCourant = 0;
			tour++;
		}
	}

	void Manager::majFinDePartie() {
		if (finDeclenchee)
			return;

		if (joueurs[joueurCourant]->getScore() >= SEUIL_FIN || piochesEpuisees()) {
			finDeclenchee = true;
			dernierTour = tour + 1;// on finit le tour en cours, puis on joue encore 1 tour
		}
	}

	bool Manager::piochesEpuisees() const {
		return piocheRessource->estVide() && piocheDorure->estVide();
	}


	//ManagerMulti 
	ManagerMulti::ManagerMulti(const std::vector<std::string>& noms) : Manager(noms) {
		if (noms.size() < 2)
			throw ManagerException("Le mode multijoueur demande entre 2 et 4 joueurs");
	}

	void ManagerMulti::jouerTour() {
		jouerTourJoueur(*joueurs[joueurCourant]);
		majFinDePartie();
		passerAuJoueurSuivant();
	}


	//ManagerSolo

	ManagerSolo::ManagerSolo(const std::string& nom)
		: Manager(std::vector<std::string>(1, nom)), ia(nullptr)
	{
		ia = new Tybor();
	}

	ManagerSolo::~ManagerSolo() {
		delete ia;
	}

	void ManagerSolo::distribuer() {
		Manager::distribuer();

		ia->initialiser(std::vector<Couleur>{ Couleur::Rouge, Couleur::Vert, Couleur::Bleu, Couleur::Violet });
	}

	static ColonneTybor creerColonne(const std::vector<const CarteRessource*>& ressources,
	                                 const std::vector<const CarteDorure*>& dorures, size_t k) {
		Couleur couleurRessource = Couleur::NaN;
		if (k < ressources.size())
			couleurRessource = ressources[k]->getCouleur();

		if (k >= dorures.size())
			return ColonneTybor(couleurRessource);

		const CarteDorure& d = *dorures[k];
		return ColonneTybor(d.getCouleur(), d.getPoints(), d.getCondition().getRessources(), false, couleurRessource);
	}

	void ManagerSolo::appliquerMouvementTybor(MouvementTybor m, size_t colonne) {
		switch (m) {
		case MouvementTybor::ValiderDorure:
		case MouvementTybor::PrendreDorure:
			piocherCarte({ SourcePioche::VisibleDorure, colonne });
			break;
		case MouvementTybor::PrendreRessource:
			piocherCarte({ SourcePioche::VisibleRessource, colonne });
			break;
		case MouvementTybor::Aucun:
			break;
		}
	}

	void ManagerSolo::jouerTour() {
		// Tour du joueur
		jouerTourJoueur(*joueurs[0]);
		majFinDePartie();

		// Tour de Tybor
		TourTybor t = ia->jouerTour(creerColonne(cartesRessourceVisibles, cartesDorureVisibles, 0),
		                            creerColonne(cartesRessourceVisibles, cartesDorureVisibles, 1));
		appliquerMouvementTybor(t.droite, 1);
		appliquerMouvementTybor(t.gauche, 0);

		if (!finDeclenchee && ia->getScore() >= SEUIL_FIN) {
			finDeclenchee = true;
			dernierTour = tour + 1;
		}

		passerAuJoueurSuivant();// 1 seul joueur : on passe directement au tour suivant
	}

	bool ManagerSolo::verifierFinPartie() const {
		// Le score de Tybor est deja pris en compte dans jouerTour() (finDeclenchee / dernierTour)
		return Manager::verifierFinPartie();
	}

}
