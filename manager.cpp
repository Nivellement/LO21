#include <iostream>
#include <algorithm>
#include <random>
#include <fstream>
#include <cstdio>
#include <memory>
#include "manager.h"

namespace Codex {



	Manager::Manager(const std::vector<std::string>& noms)
		: nomsJoueurs(noms), piocheRessource(nullptr), piocheObjectif(nullptr),
		  piocheDorure(nullptr), piocheDepart(nullptr),
		  joueurCourant(0), tour(1), finDeclenchee(false), dernierTour(0)
	{
		if (noms.size() < 1 || noms.size() > 4)
			throw ManagerException("Il faut entre 1 et 4 joueurs");


		piocheRessource = new PiocheRessource(jeu.getCartesRessource());
		piocheObjectif = new PiocheObjectif(jeu.getCartesObjectif());
		piocheDorure = new PiocheDorure(jeu.getCartesDorure());
		piocheDepart = new PiocheDepart(jeu.getCartesDepart());
	}

	Manager::~Manager() {
		for (size_t k = 0; k < joueurs.size(); k++)
			delete joueurs[k];
		delete piocheRessource;
		delete piocheObjectif;
		delete piocheDorure;
		delete piocheDepart;//Chacun de ces éléments utilisent des pointeurs je crois
	}

	int Manager::lireEntier(int min, int max) const {
		int valeur;
		while (true) {
			if (std::cin >> valeur) {
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // jette le reste de la ligne
				if (valeur >= min && valeur <= max)
					return valeur;
				std::cout << "Le choix doit etre entre " << min << " et " << max << " : ";
			} else {
				if (std::cin.eof())// plus rien a lire (Ctrl+D ou fichier fini) : sinon on boucle a l'infini
                throw ManagerException("Plus rien a lire au clavier, partie arretee");
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "Entre un nombre : ";
			}
		}
	}

	//Mise en place
	void Manager::distribuer() {
		// Regle : le premier joueur est tire au hasard (on melange l'ordre des joueurs)
		static std::mt19937 generateur(std::random_device{}());
		std::shuffle(nomsJoueurs.begin(), nomsJoueurs.end(), generateur);

		initialiserCartesVisibles();
		creerJoueurs();
		distribuerMains();
		distribuerObjectifs();

		joueurCourant = 0;
		tour = 1;
		finDeclenchee = false;
		dernierTour = 0;
	}

	void Manager::creerJoueurs() {
		cout <<  "┌─────────────────────────────────────────────┐ \n";
		cout <<  "│  Phase d'assignation de la carte de départ  │ \n";
		cout <<  "└─────────────────────────────────────────────┘ \n";

		afficherPioches();

		for (size_t k = 0; k < nomsJoueurs.size(); k++) {
			const CarteDepart& depart = piocheDepart->piocher();
			Face f = choisirFaceDepart(nomsJoueurs[k], depart);
			joueurs.push_back(new Joueur(nomsJoueurs[k], depart, f));
			historique.push_back({ depart.getId(), static_cast<int>(f) });
		}
	}

	void Manager::distribuerMains() {
		cout <<  "┌─────────────────────────────────────────────┐ \n";
		cout <<  "│           Constitution des mains            │ \n";
		cout <<  "└─────────────────────────────────────────────┘ \n\n";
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

	void Manager::affichageObjectifsCommuns(ostream& os) const {
		cout << "\n### Voici les objectifs communs : ###\n";
		objectifsCommuns[0]->afficherRecto(os);
		cout << "\n";
		objectifsCommuns[1]->afficherRecto(os);
		cout << "\n";
	}

	void Manager::distribuerObjectifs() {
		// 2 objectifs communs
		cout <<  "┌─────────────────────────────────────────────┐ \n";
		cout <<  "│           Distribution des objectifs        │ \n";
		cout <<  "└─────────────────────────────────────────────┘ \n";
		objectifsCommuns.push_back(&piocheObjectif->piocher());
		objectifsCommuns.push_back(&piocheObjectif->piocher());
		affichageObjectifsCommuns(cout);

		// Chaque joueur en pioche 2, en garde 1, l'autre retourne au fond de la pioche
		for (size_t k = 0; k < joueurs.size(); k++) {
			const CarteObjectif& a = piocheObjectif->piocher();
			const CarteObjectif& b = piocheObjectif->piocher();
			const CarteObjectif& choisi = choisirObjectifSecret(joueurs[k]->getNom(), a, b);

			joueurs[k]->setObjectifSecret(choisi);
			if (&choisi == &a)
				piocheObjectif->remettreAuFond(&b);
			else
				piocheObjectif->remettreAuFond(&a);
		}
	}

	void Manager::afficherPiocheRessourceEtCartesVisibles() const {
		cout << "\n# ===================================== Pioche Ressource =====================================\n" ;
		piocheRessource->afficher(cout);
		// il peut rester 0, 1 ou 2 cartes visibles quand la pioche est vide
		for (size_t k = 0; k < cartesRessourceVisibles.size(); k++) {
			cout << "\n";
			cartesRessourceVisibles[k]->afficherRecto(cout);
		}
	}

	void Manager::afficherPiocheDorureEtCartesVisibles() const {
		cout << "\n# ===================================== Pioche Dorure =====================================\n" ;
		piocheDorure->afficher(cout);
		// il peut rester 0, 1 ou 2 cartes visibles ; une carte visible se montre sur son recto
		for (size_t k = 0; k < cartesDorureVisibles.size(); k++) {
			cout << "\n";
			cartesDorureVisibles[k]->afficherRecto(cout);
		}
	}

	void Manager::afficherPioches() const {
		afficherPiocheRessourceEtCartesVisibles();
		afficherPiocheDorureEtCartesVisibles();
	}

	//Deroulement
	void Manager::jouerPartie() {
		if (joueurs.empty())// partie neuve : une partie chargee a deja ses joueurs
			distribuer();
		while (!verifierFinPartie()) {
			sauvegarder(FICHIER_SAUVEGARDE);// au debut de chaque tour : c'est la qu'on reprendra
			jouerTour();
		}
		std::remove(FICHIER_SAUVEGARDE.c_str());// partie terminee : plus rien a reprendre
		calculerScoresFinaux();
		afficherResultats();
	}

	//Sauvegarde et reprise

	const std::string Manager::FICHIER_SAUVEGARDE = "sauvegarde_codex.txt";

	// Un fichier texte, une ligne par element : une etiquette, puis les valeurs. Les cartes sont ecrites par leur id.
	// Le plateau n'est pas ecrit case par case : on ecrit l'historique des poses, que charger() rejoue.
	void Manager::sauvegarder(const std::string& fichier) const {
		std::ofstream f(fichier);
		if (!f)
			throw ManagerException("Impossible d'ecrire la sauvegarde " + fichier);

		auto ecrireCartes = [&f](const char* etiquette, const auto& cartes) {
			f << etiquette << ' ' << cartes.size();
			for (const auto* c : cartes)
				f << ' ' << c->getId();
			f << '\n';
		};

		f << "joueurs " << joueurs.size() << '\n';
		for (const Joueur* j : joueurs)
			f << j->getNom() << '\n';// seul sur sa ligne : un nom peut contenir des espaces
		f << "etat " << tour << ' ' << joueurCourant << ' ' << finDeclenchee << ' ' << dernierTour << '\n';
		ecrireCartes("piocheRessource", piocheRessource->getCartes());
		ecrireCartes("piocheDorure", piocheDorure->getCartes());
		ecrireCartes("piocheDepart", piocheDepart->getCartes());
		ecrireCartes("piocheObjectif", piocheObjectif->getCartes());
		ecrireCartes("visiblesRessource", cartesRessourceVisibles);
		ecrireCartes("visiblesDorure", cartesDorureVisibles);
		ecrireCartes("objectifsCommuns", objectifsCommuns);
		for (size_t k = 0; k < joueurs.size(); k++) {
			std::vector<const Carte*> main;
			for (size_t c = 0; c < joueurs[k]->getNbCartesMain(); c++)
				main.push_back(&joueurs[k]->getCarteMain(c));
			f << "joueur " << joueurs[k]->getScore() << ' ' << joueurs[k]->getObjectifSecret().getId() << '\n';
			ecrireCartes("main", main);
			f << "poses " << historique[k].size();
			for (int x : historique[k])
				f << ' ' << x;
			f << '\n';
		}
		sauvegarderIA(f);
	}

	Manager* Manager::charger(const std::string& fichier) {
		std::ifstream f(fichier);
		if (!f)
			throw ManagerException("Impossible d'ouvrir la sauvegarde " + fichier);
		std::string etiquette;

		// Les noms d'abord : 1 joueur = partie solo, sinon multijoueur
		size_t nb = 0;
		f >> etiquette >> nb >> std::ws;
		std::vector<std::string> noms(nb < 5 ? nb : 0);
		for (std::string& nom : noms)
			std::getline(f, nom);
		std::unique_ptr<Manager> m;// detruit tout si le fichier est abime
		if (noms.size() == 1)
			m.reset(new ManagerSolo(noms[0]));
		else
			m.reset(new ManagerMulti(noms));// ManagerException si le nombre de joueurs est faux

		auto lireListe = [&]() {// "etiquette n v1 ... vn"
			size_t n = 0;
			f >> etiquette >> n;
			if (!f || n > 1000)
				throw ManagerException("Sauvegarde abimee : " + fichier);
			std::vector<int> v(n);
			for (int& x : v)
				f >> x;
			return v;
		};
		auto carte = [&m](int id) -> const Carte* {// la carte du Jeu de ce Manager qui a cet id
			for (const Carte* c : m->jeu.getCartesRessource()) if (c->getId() == id) return c;
			for (const Carte* c : m->jeu.getCartesDorure()) if (c->getId() == id) return c;
			for (const Carte* c : m->jeu.getCartesDepart()) if (c->getId() == id) return c;
			for (const Carte* c : m->jeu.getCartesObjectif()) if (c->getId() == id) return c;
			throw ManagerException("Sauvegarde abimee : carte " + std::to_string(id) + " inconnue");
		};
		auto lirePioche = [&](Pioche* p) {// meme ordre que dans le fichier (le constructeur l'avait melangee)
			while (!p->estVide())
				p->piocher();
			std::vector<int> ids = lireListe();
			for (size_t k = ids.size(); k > 0; k--)
				p->remettreAuFond(carte(ids[k - 1]));
		};

		f >> etiquette >> m->tour >> m->joueurCourant >> m->finDeclenchee >> m->dernierTour;
		lirePioche(m->piocheRessource);
		lirePioche(m->piocheDorure);
		lirePioche(m->piocheDepart);
		lirePioche(m->piocheObjectif);
		for (int id : lireListe())
			m->cartesRessourceVisibles.push_back(static_cast<const CarteRessource*>(carte(id)));
		for (int id : lireListe())
			m->cartesDorureVisibles.push_back(static_cast<const CarteDorure*>(carte(id)));
		for (int id : lireListe())
			m->objectifsCommuns.push_back(static_cast<const CarteObjectif*>(carte(id)));

		for (size_t k = 0; k < noms.size(); k++) {
			size_t score = 0;
			int objectif = 0;
			f >> etiquette >> score >> objectif;
			std::vector<int> main = lireListe();
			std::vector<int> poses = lireListe();
			if (poses.size() % 4 != 2)
				throw ManagerException("Sauvegarde abimee : " + fichier);

			// Carte de depart, puis chaque pose rejouee dans l'ordre : on retrouve le meme plateau
			Joueur* joueur = new Joueur(noms[k], *static_cast<const CarteDepart*>(carte(poses[0])), static_cast<Face>(poses[1]));
			m->joueurs.push_back(joueur);
			m->historique.push_back(poses);
			for (size_t p = 2; p < poses.size(); p += 4) {
				const CartePlacement& c = *static_cast<const CartePlacement*>(carte(poses[p]));
				const Face face = static_cast<Face>(poses[p + 1]);
				const size_t i = poses[p + 2], j = poses[p + 3];
				if (!joueur->getPlateau().peutAjouterCarte(c, face, i, j))
					throw ManagerException("Sauvegarde abimee : pose impossible");
				joueur->getPlateau().ajouterCarte(c, face, i, j);
			}
			joueur->ajouterPoints(score);
			for (int id : main)
				joueur->ajouterCarteMain(*static_cast<const CartePlacement*>(carte(id)));
			joueur->setObjectifSecret(*static_cast<const CarteObjectif*>(carte(objectif)));
		}
		m->chargerIA(f);// Tybor en solo
		if (!f)
			throw ManagerException("Sauvegarde abimee ou incomplete : " + fichier);
		return m.release();
	}

	bool Manager::verifierFinPartie() const {
		// La partie s'arrete quand le dernier tour a ete joue en entier
		return finDeclenchee && tour > dernierTour;
	}

	// Points rapportes par un objectif sur un plateau :
	// points de la carte x nombre de fois ou l'ensemble de ressources de la condition est present
	// Chaque condition sait compter ses points (calculerPoints est virtuelle)
static size_t pointsObjectif(const CarteObjectif& o, const Plateau& p) {
    return o.getConditionScore()->calculerPoints(p);
}

	//Permet de calculer le score obtenu avec les cartesObjectifs communs et secrets
	//A quoi sert @Ulysse avecObjectifSecret car le seul cas d'utilisation de calculerScoreFin c'est avec true a la place
	//(un seule utilisation de calculerScore dans calculerScoreFinaux : calculerScoreFin(...., true)
	//Je pense qu'on peut enlever cet attribut et donc modifier legerement la methode mais rien d'important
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
		if (scoresFinauxCalcules)// deja fait : sinon les objectifs seraient comptes 2 fois
			return;
		scoresFinauxCalcules = true;
		for (size_t k = 0; k < joueurs.size(); k++) {
			const size_t scoreFinal = calculerScoreFin(*joueurs[k], true);
			joueurs[k]->ajouterPoints(scoreFinal - joueurs[k]->getScore());
		}
	}

	// Le plus de points gagne. En cas d'egalite : celui qui a le plus de points d'objectifs.
// Si c'est encore egal, la victoire est partagee (plusieurs gagnants).
std::vector<const Joueur*> Manager::getGagnants() const {
    // points des objectifs (2 communs + secret) = score de fin - score sur la piste
    auto pointsObjectifs = [this](const Joueur& j) { return calculerScoreFin(j, true) - j.getScore(); };

    size_t max = 0;
    for (size_t k = 0; k < joueurs.size(); k++)
        if (joueurs[k]->getScore() > max)
            max = joueurs[k]->getScore();

    size_t maxObjectifs = 0;
    for (size_t k = 0; k < joueurs.size(); k++)
        if (joueurs[k]->getScore() == max && pointsObjectifs(*joueurs[k]) > maxObjectifs)
            maxObjectifs = pointsObjectifs(*joueurs[k]);

    std::vector<const Joueur*> gagnants;
    for (size_t k = 0; k < joueurs.size(); k++)
        if (joueurs[k]->getScore() == max && pointsObjectifs(*joueurs[k]) == maxObjectifs)
            gagnants.push_back(joueurs[k]);
    return gagnants;
}


	//Tour d'un joueur
	void Manager::jouerTourJoueur(Joueur& j) {
		// Regle : il faut toujours poser une carte. Si aucune pose n'existe (cas non prevu par les regles,
// jamais rencontre en partie), on le signale par une erreur au lieu de boucler dans choisirCoup
if (!peutPoser(j))
    throw ManagerException(j.getNom() + " ne peut poser aucune carte : situation non prevue par les regles");
		// 1) Poser une carte
		Coup c = choisirCoup(j);
		/* PAS NECESSAIRE : VERIFS DANS choisirCoup
		 *
		 *while (!coupValide(j, c)) {
			std::cout << "Coup invalide, recommence.\n";
			c = choisirCoup(j);
		}
		*/

		appliquerCoup(j, c);

		// 2) Piocher une carte (s'il reste quelque chose a piocher)
		if (plusDeCartesAPrendre() )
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

		// Emplacement sur le plateau
		try {
			if (!j.getPlateau().peutAjouterCarte(carte, c.face, c.i, c.j))
				return false;
		}
		catch (CarteException&) {
			return false;// position hors du plateau
		}

		// Le cout d'une Dorure posee au recto est deja verifie dans Plateau::peutAjouterCarte
		return true;
	}

	void Manager::appliquerCoup(Joueur& j, const Coup& c) {
		const CartePlacement& carte = j.getCarteMain(c.indiceMain);

		j.getPlateau().ajouterCarte(carte, c.face, c.i, c.j);
		for (size_t k = 0; k < joueurs.size(); k++)// historique des poses, pour la sauvegarde
			if (joueurs[k] == &j)
				historique[k].insert(historique[k].end(), { carte.getId(), static_cast<int>(c.face), static_cast<int>(c.i), static_cast<int>(c.j) });

		// Une carte posee sur son verso ne rapporte pas de points
		if (c.face == Face::Recto) {
    // Dorure : points de sa condition, calcules juste apres la pose (coins recouverts, objets...)
    const CarteDorure* d = dynamic_cast<const CarteDorure*>(&carte);
    if (d != nullptr)
        j.ajouterPoints(d->getPointsCarte(j.getPlateau()));
    else
        j.ajouterPoints(carte.getPoints());
}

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
		std::cout << "\n" << nom << ", voici ta carte de depart :\n" << carte << "\n";
		std::cout << "Face (0 = recto, 1 = verso) : ";
		int r = lireEntier(0, 1);
		if (r == 1)
			return Face::Verso;
		return Face::Recto;
	}

	const CarteObjectif& Manager::choisirObjectifSecret(const std::string& nom, const CarteObjectif& a, const CarteObjectif& b) const {
		std::cout << nom << ", choisis ton objectif secret :\n";
		std::cout << "0 :\n" << a << "\n1 :\n" << b << "\n";
		std::cout << "Choix : ";
		int r = lireEntier(0, 1);
		if (r == 1)
			return b;
		return a;
	}

	Coup Manager::choisirCoup(const Joueur& j) const {
    std::cout << "\n--- Tour de " << j.getNom() << " (score : " << j.getScore() << ") ---\n";
    menuInformations(j);

    std::cout << "\nVotre main :\n";
    for (size_t k = 0; k < j.getNbCartesMain(); k++)
        std::cout << k << " :\n" << j.getCarteMain(k) << "\n";

    while (true) {
        Coup c;
        std::cout << "\nCarte a poser : ";
        c.indiceMain = lireEntier(0, static_cast<int>(j.getNbCartesMain()) - 1);
        std::cout << "Face (0 = recto, 1 = verso) : ";
        c.face = (lireEntier(0, 1) == 0) ? Face::Recto : Face::Verso;

        const CartePlacement& carte = j.getCarteMain(c.indiceMain);
        std::vector<std::pair<size_t, size_t>> coups = j.getPlateau().emplacementsDisponibles(carte, c.face);
        if (coups.empty()) { // ex : Dorure au recto sans les ressources
            std::cout << "Impossible de poser cette carte sur cette face, choisissez autre chose.\n";
            continue;
        }

        j.getPlateau().afficher(std::cout);
        affichageCoupsPossibles(carte, c.face, j); // liste numerotee des positions
        std::cout << coups.size() << " : changer de carte\nPosition : ";
        const size_t choix = static_cast<size_t>(lireEntier(0, static_cast<int>(coups.size())));
        if (choix == coups.size())
            continue;

        c.i = coups[choix].first;
        c.j = coups[choix].second;
        return c;
    }
}


	ChoixPioche Manager::choixSourcePioche(const Pioche& pioche) const {

		const PiocheDorure* pd = dynamic_cast<const PiocheDorure*>(&pioche);
		const PiocheRessource* pr = dynamic_cast<const PiocheRessource*>(&pioche);
		ChoixPioche choix;

		if (pd != nullptr) {
			afficherPiocheDorureEtCartesVisibles();
			cout << "\n"
		   "\nChoisissez une carte : \n";
			std::cout << "0 = dorure cachee, 1 = 1ere dorure visible, 2 : 2eme dorure visible : ";
			int i = lireEntier(0, 2);
			if (i == 0) {
				choix.source = SourcePioche::CacheeDorure;
			}
			else if (i == 1) {
				choix.source = SourcePioche::VisibleDorure;
				choix.indice = 0;
			}
			else if (i == 2) {
				choix.source = SourcePioche::VisibleDorure;
				choix.indice = 1;
			}

		}

		if (pr != nullptr) {
			afficherPiocheRessourceEtCartesVisibles();
			cout << "\nChoisissez une carte : \n";
			std::cout << "0 = ressource cachee, 1 = 1ere ressource visible, 2 : 2eme ressource visible : ";
			int i = lireEntier(0, 2);
			if (i == 0) {
				choix.source = SourcePioche::CacheeRessource;
			}
			else if (i == 1) {
				choix.source = SourcePioche::VisibleRessource;
				choix.indice = 0;
			}
			else if (i == 2) {
				choix.source = SourcePioche::VisibleRessource;
				choix.indice = 1;
			}

		}

		return choix; //Normalement il sera forcement initialise car la pioche est forcement l'un des 2 types de Pioche
	}


	ChoixPioche Manager::choisirPioche(const Joueur& j) const {
		//Pour proposer au joueur les bonnes informations on verifie si les pioches et les cartesVisibles sont vides
		const bool ressourceOk = !piocheRessource->estVide() || !cartesRessourceVisibles.empty();
		const bool dorureOk    = !piocheDorure->estVide()    || !cartesDorureVisibles.empty();

		if (ressourceOk && dorureOk) {
			std::cout << j.getNom() << ", quelle pioche ? (0 = ressource, 1 = dorure) : ";

			int r = lireEntier(0, 1);
if (r == 0) return choixSourcePioche(*piocheRessource);
else return choixSourcePioche(*piocheDorure);		}
		//Dans ce cas l'une des deux pioches est bonne ou aucune des deux
		//Si aucune des 2 est bonne alors c'est pas grave d'appeler choixSourcePioche sur l'une des deux car la methode s'occupe du cas vide
		if (dorureOk) return choixSourcePioche(*piocheDorure);
		return choixSourcePioche(*piocheRessource);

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
		cartePoseeCeTour = false;
		cartePiocheeCeTour = false;
		joueurCourant++;
		if (joueurCourant >= joueurs.size()) {
			joueurCourant = 0;
			tour++;
		}
	}

	void Manager::majFinDePartie() {
		if (finDeclenchee)
			return;

		if (joueurs[joueurCourant]->getScore() >= SEUIL_FIN || plusDeCartesAPrendre()) {
			finDeclenchee = true;
			dernierTour = tour + 1;// on finit le tour en cours, puis on joue encore 1 tour
		}
	}
// Regle (livret francais) : la fin est declenchee "s'il n'y a plus de cartes a prendre sur la table",
// donc pioches vides ET plus aucune carte visible
bool Manager::plusDeCartesAPrendre() const {
    return piochesEpuisees() && cartesRessourceVisibles.empty() && cartesDorureVisibles.empty();
}
	bool Manager::piochesEpuisees() const {
		return piocheRessource->estVide() && piocheDorure->estVide();
	}

	void Manager::afficherResultats() const {
		cout <<  "┌─────────────────────────────────────────────┐ \n";
		cout <<  "│                Fin de Partie                │ \n";
		cout <<  "└─────────────────────────────────────────────┘ \n";
		for (size_t i = 0; i < joueurs.size(); i++) {
			cout << joueurs[i]->getNom() << " : " << joueurs[i]->getScore() << " points\n";
		}
		for (const auto& joueur : getGagnants()) {
			cout << "Gagnant : " << joueur->getNom() << " : " << joueur->getScore() << endl;
		}
	}

	void Manager::menuInformations(const Joueur& j) const {
		cout << "Souhaitez-vous avoir des informations sur l'état actuel de la partie (0 = NON, 1 = OUI) : ";
		size_t choix = lireEntier(0, 1);
		while (choix) {
			std::cout << "\n--- Informations ---\n"
					  << " 0 : continuer mon tour\n"
					  << " 1 : mon plateau\n"
					  << " 2 : le plateau d'un autre joueur\n"
					  << " 3 : les pioches et cartes visibles\n"
					  << " 4 : les objectifs\n"
					  << " 5 : les scores\n"
					  << "Choix : ";
			switch (lireEntier(0, 5)) {
				case 0: return;
				case 1:
					j.getPlateau().afficher(std::cout);
					j.getPlateau().afficherRessources(std::cout);
					break;
				case 2: {
					for (size_t k = 0; k < joueurs.size(); k++)
						std::cout << " " << k << " : " << joueurs[k]->getNom() << "\n";
					std::cout << "Quel joueur : ";
					size_t k = static_cast<size_t>(lireEntier(0, static_cast<int>(joueurs.size()) - 1));
					joueurs[k]->getPlateau().afficher(std::cout);
					break;
				}
				case 3: afficherPioches(); break;
				case 4:
					affichageObjectifsCommuns(std::cout);
					std::cout << "Ton objectif secret :\n";
					j.getObjectifSecret().afficherRecto(std::cout);
					break;
				case 5:
					for (size_t k = 0; k < joueurs.size(); k++)
						std::cout << joueurs[k]->getNom() << " : " << joueurs[k]->getScore() << " points\n";
					break;
			}
		}
	}

	//Methode qui affiche les coups dispo et renvoie le nombre de coup dispo
	size_t Manager::affichageCoupsPossibles(const CartePlacement& c, const Face& f, const Joueur& j) const {
		cout << "\n" <<j.getNom() << ", voici les coups que vous pouvez jouer : \n";
		vector<pair<size_t, size_t>> coupsPossibles = j.getPlateau().emplacementsDisponibles(c, f);
		size_t i = 0;
		for (const auto& k : coupsPossibles) {
			cout << i << " : <" << k.first << ", " << k.second << ">\n";
			i++;
		}

		return i;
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

ManagerSolo::ManagerSolo(const std::string& nom, Difficulte d)
    : Manager(std::vector<std::string>(1, nom)), ia(nullptr)
{
    ia = new Tybor(d);
}

ManagerSolo::~ManagerSolo() {
    delete ia;
}

void ManagerSolo::distribuer() {
    // Regle du mode solo : on installe Tybor avant la mise en place du joueur
    mettreEnPlaceTybor();
    Manager::distribuer();
}

// Tybor commence avec des cartes Ressource de couleurs differentes, verso visible (4, ou 2 en facile).
// Si la couleur de la carte piochee est deja prise, la carte retourne au fond de la pioche.
void ManagerSolo::mettreEnPlaceTybor() {
    std::vector<Couleur> couleurs;
    size_t essais = 0;// securite si la pioche n'a pas assez de couleurs differentes
    while (couleurs.size() < ia->getNbCartesDepart() && !piocheRessource->estVide()
           && essais < jeu.getNbCartesRessource()) {
        const CarteRessource& c = piocheRessource->piocher();
        bool dejaPrise = false;
        for (Couleur coul : couleurs)
            if (coul == c.getCouleur())
                dejaPrise = true;

        if (dejaPrise)
            piocheRessource->remettreAuFond(&c);
        else
            couleurs.push_back(c.getCouleur());
        essais++;
    }
    ia->initialiser(couleurs);// TyborException s'il manque des couleurs
    std::cout << "Mise en place de Tybor :\n" << *ia;
}

static bool estUnObjet(RessourceType r) {
    return r == RessourceType::Plume || r == RessourceType::Encrier || r == RessourceType::Manuscrit;
}

// Couleur des cartes qui donnent cette ressource (NaN pour un objet)
static Couleur couleurDeRessource(RessourceType r) {
    switch (r) {
        case RessourceType::Ch:      return Couleur::Rouge;
        case RessourceType::Feuille: return Couleur::Vert;
        case RessourceType::Loup:    return Couleur::Bleu;
        case RessourceType::Insecte: return Couleur::Violet;
        default:                     return Couleur::NaN;
    }
}

// true si un coin de la Dorure montre cet objet.
// On regarde les 2 faces : le dos d'une Dorure n'a jamais d'objet, donc ca ne change rien.
static bool montreObjet(const CarteDorure& d, RessourceType objet) {
    const Position coins[4] = { Position::HG, Position::HD, Position::BG, Position::BD };
    for (Position p : coins) {
        if (d.getCoin(p, Face::Recto).getRessource() == objet || d.getCoin(p, Face::Verso).getRessource() == objet)
            return true;
    }
    return false;
}

// Couleur la plus presente dans un objectif de motif (ex : 2 rouges + 1 verte -> rouge)
static Couleur couleurPrincipale(const std::vector<Couleur>& couleurs) {
    const Couleur possibles[4] = { Couleur::Rouge, Couleur::Vert, Couleur::Bleu, Couleur::Violet };
    Couleur meilleure = Couleur::NaN;
    size_t max = 0;
    for (Couleur c : possibles) {
        size_t nb = 0;
        for (Couleur x : couleurs)
            if (x == c)
                nb++;
        if (nb > max) {
            max = nb;
            meilleure = c;
        }
    }
    return meilleure;
}

// Regle solo : une Dorure correspond a un objectif commun si elle montre un objet de l'objectif
// (plume, encrier, manuscrit) ou si elle a la couleur principale de l'objectif
bool ManagerSolo::correspondObjectif(const CarteDorure& d) const {
    for (const CarteObjectif* o : objectifsCommuns) {
        const ConditionScore* cond = o->getConditionScore();

        const ConditionScoreRessource* condRes = dynamic_cast<const ConditionScoreRessource*>(cond);
        if (condRes != nullptr) {
            for (RessourceType r : condRes->getConditionRessource()) {
                if (estUnObjet(r) && montreObjet(d, r))
                    return true;
                if (!estUnObjet(r) && couleurDeRessource(r) == d.getCouleur())
                    return true;
            }
        }

        // Objectif de motif : la couleur la plus presente dans le motif
        const ConditionScoreMotif* condMotif = dynamic_cast<const ConditionScoreMotif*>(cond);
        if (condMotif != nullptr && couleurPrincipale(condMotif->getCouleurs()) == d.getCouleur())
            return true;
    }
    return false;
}

// Infos de la colonne k (0 = gauche, 1 = droite) : la Dorure visible et la Ressource visible
ColonneTybor ManagerSolo::creerColonne(size_t k) const {
    Couleur couleurRessource = Couleur::NaN;// NaN : plus de carte Ressource dans la colonne
    if (k < cartesRessourceVisibles.size())
        couleurRessource = cartesRessourceVisibles[k]->getCouleur();

    if (k >= cartesDorureVisibles.size())
        return ColonneTybor(couleurRessource);

    const CarteDorure& d = *cartesDorureVisibles[k];
    // Tybor marque le chiffre imprime sur la carte, sans tenir compte de la condition
    return ColonneTybor(d.getCouleur(), d.getCondition().getCoeffPoints(), d.getRessourcesRequises(),
                        correspondObjectif(d), couleurRessource);
}

// La carte choisie quitte la colonne et piocherCarte la remplace par une carte de la pioche.
// Une Dorure validee est defaussee ; une carte prise va chez Tybor (il ne garde que sa couleur).
void ManagerSolo::appliquerMouvementTybor(MouvementTybor m, size_t k) {
    switch (m) {
        case MouvementTybor::ValiderDorure:
        case MouvementTybor::PrendreDorure:
            piocherCarte({ SourcePioche::VisibleDorure, k });
            break;
        case MouvementTybor::PrendreRessource:
            piocherCarte({ SourcePioche::VisibleRessource, k });
            break;
        case MouvementTybor::Aucun:
            break;
    }
}

static const char* texteMouvement(MouvementTybor m) {
    switch (m) {
        case MouvementTybor::ValiderDorure:    return "valide la Dorure et marque ses points";
        case MouvementTybor::PrendreDorure:    return "prend la Dorure";
        case MouvementTybor::PrendreRessource: return "prend la carte Ressource";
        case MouvementTybor::Aucun:            return "rien (colonne vide)";
    }
    return "";
}

void ManagerSolo::jouerTour() {
    jouerTourJoueur(*joueurs[0]);
    majFinDePartie();
    jouerTourTybor();
    passerAuJoueurSuivant();// 1 seul joueur : on passe directement au tour suivant
}

// Une carte dans la colonne de gauche, une dans celle de droite
void ManagerSolo::jouerTourTybor() {
    TourTybor t = ia->jouerTour(creerColonne(0), creerColonne(1));

    // On retire d'abord a droite : quand une pioche est vide, piocherCarte enleve la carte
    // du vecteur, et la carte de droite passerait a l'indice 0
    appliquerMouvementTybor(t.droite, 1);
    appliquerMouvementTybor(t.gauche, 0);

    std::cout << "\n--- Tour de Tybor ---\n"
              << "Colonne de gauche : " << texteMouvement(t.gauche) << "\n"
              << "Colonne de droite : " << texteMouvement(t.droite) << "\n"
              << *ia;

    // Tybor peut aussi declencher la fin de partie
    if (!finDeclenchee && (ia->getScore() >= SEUIL_FIN || plusDeCartesAPrendre())) {
        finDeclenchee = true;
        dernierTour = tour + 1;
    }
}

// Tybor ne compte pas les objectifs : on compare son score au score final du joueur
void ManagerSolo::afficherResultats() const {
    const Joueur& j = *joueurs[0];
    std::cout << "\n===== Fin de partie =====\n"
              << j.getNom() << " : " << j.getScore() << " points (objectifs compris)\n"
              << "Tybor : " << ia->getScore() << " points\n";
    if (joueurGagne())
        std::cout << "Bravo, tu bats Tybor !\n";
    else if (j.getScore() < ia->getScore())
        std::cout << "Tybor gagne la partie.\n";
    else // regle solo : il faut PLUS de points que Tybor pour gagner
        std::cout << "Egalite : il faut plus de points que Tybor pour gagner, tu ne gagnes pas cette partie.\n";}
bool ManagerSolo::joueurGagne() const {
    return joueurs[0]->getScore() > ia->getScore();
}

bool ManagerSolo::verifierFinPartie() const {
    // Le score de Tybor est deja pris en compte dans jouerTourTybor() (finDeclenchee / dernierTour)
    return Manager::verifierFinPartie();
}

//Etapes d'un tour pour Qt

bool Manager::poserCarte(const Coup& c) {
    Joueur& j = *joueurs[joueurCourant];
    if (cartePoseeCeTour || !coupValide(j, c))// une seule carte par tour
        return false;
    appliquerCoup(j, c);
    cartePoseeCeTour = true;
    return true;
}

bool Manager::piocher(const ChoixPioche& choix) {
    // on pioche apres avoir pose, et une seule fois par tour
    if (!cartePoseeCeTour || cartePiocheeCeTour || !sourceDisponible(choix))
        return false;
    joueurs[joueurCourant]->ajouterCarteMain(piocherCarte(choix));
    cartePiocheeCeTour = true;
    return true;
}

bool Manager::peutPoser(const Joueur& j) const {
    for (size_t k = 0; k < j.getNbCartesMain(); k++)
        for (Face f : {Face::Recto, Face::Verso})
            if (!j.getPlateau().emplacementsDisponibles(j.getCarteMain(k), f).empty())
                return true;
    return false;
}

bool Manager::tourComplet() const {
    // Regle : poser une carte, puis en piocher une (sauf s'il n'y a plus rien a prendre)
    return cartePoseeCeTour && (cartePiocheeCeTour || plusDeCartesAPrendre());
}
bool Manager::finirTour() {
    if (!tourComplet())
        return false;
    majFinDePartie();
    passerAuJoueurSuivant();
    return true;
}

bool ManagerSolo::finirTour() {
    if (!tourComplet())// Tybor ne joue pas tant que le joueur n'a pas fini son tour
        return false;
    majFinDePartie();
    jouerTourTybor();
    passerAuJoueurSuivant();
    return true;
}

}
