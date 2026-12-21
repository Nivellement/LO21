#ifndef CODEX_NATURALIS_MANAGER_H
#define CODEX_NATURALIS_MANAGER_H

#include <cstddef>
#include <string>
#include <vector>
#include "jeu.h"
#include "player.h"
#include "pioche.h"
#include "iA.h"
#include "tybor.h"
#include <limits>
namespace Codex {

	class ManagerException {
		std::string info;
	public:
		ManagerException(const std::string& i) : info(i) {}
		const std::string& getInfo() const { return info; }
	};


	// Ou piocher en fin de tour (type dorure ou ressource, face visible ou cachee)
	enum class SourcePioche { CacheeRessource, CacheeDorure, VisibleRessource, VisibleDorure };

	struct ChoixPioche {
		SourcePioche source;
		size_t indice;
	};

	// Une action de pose, decidee par le joueur (ou l'IA) puis verifiee et executee par le Manager
	struct Coup {
		size_t indiceMain;
		size_t i;//Position sur le plateau visé
		size_t j;
		Face face;// Face::Recto ou Face::Verso
	};


	class Manager {
	protected:
		Jeu jeu;// declaré AVANT les pioches: elles se construisent a partir de lui
		std::vector<std::string> nomsJoueurs;// un Joueur ne peut etre cree qu'une fois sa carte depart connue: on garde les noms
		std::vector<Joueur*> joueurs;// crees dans distribuer(), detruits dans ~Manager()
		PiocheRessource* piocheRessource;
		PiocheObjectif* piocheObjectif;
		PiocheDorure* piocheDorure;
		PiocheDepart* piocheDepart;

		std::vector<const CarteRessource*> cartesRessourceVisibles;// 2 cartes face visible
		std::vector<const CarteDorure*> cartesDorureVisibles;// 2 cartes face visible
		std::vector<const CarteObjectif*> objectifsCommuns;// 2 objectifs communs

		size_t joueurCourant;// indice dans joueurs
		size_t tour;// numero du tour (commence a 1), augmente quand tous les joueurs ont joue
		bool finDeclenchee;// un joueur a atteint SEUIL_FIN points ou les pioches sont epuisees
		size_t dernierTour;// numero du dernier tour a jouer, n'a de sens que si finDeclenchee
bool cartePoseeCeTour = false;   // Qt : une seule pose par tour, avant la pioche
bool cartePiocheeCeTour = false; // Qt : une seule pioche par tour
bool scoresFinauxCalcules = false; // les objectifs ne sont ajoutes qu'une fois
		// Pour la sauvegarde, par joueur : id de la carte depart, face, puis (id, face, i, j) de chaque carte posee.
		// Rejouer ces poses dans l'ordre reconstruit exactement le meme plateau.
		std::vector<std::vector<int>> historique;

		static const size_t SEUIL_FIN = 20;

		// Cree les pioches a partir du Jeu. noms : de 1 a 4 noms, sinon ManagerException
		explicit Manager(const std::vector<std::string>& noms);

	public:
		virtual ~Manager();// detruit les joueurs et les pioches
		Manager(const Manager&) = delete;
		Manager& operator=(const Manager&) = delete;

		void afficherPiocheDorureEtCartesVisibles() const;
		void afficherPiocheRessourceEtCartesVisibles() const;
		virtual void afficherPioches() const;
		virtual void distribuer();// mise en place complete (voir README)
		virtual void jouerTour() = 0;
		virtual bool verifierFinPartie() const;// true quand le dernier tour est termine

		void jouerPartie();// distribuer() (sauf partie chargee), boucle de jouerTour() avec sauvegarde, calculerScoresFinaux()

		// Sauvegarde et reprise d'une partie (fichier texte). jouerPartie() sauvegarde au debut de chaque tour
		// et supprime le fichier a la fin. charger() renvoie un ManagerSolo (1 joueur) ou un ManagerMulti,
		// a detruire par l'appelant ; ManagerException si le fichier est absent ou abime.
		static const std::string FICHIER_SAUVEGARDE;
		void sauvegarder(const std::string& fichier) const;
		static Manager* charger(const std::string& fichier);
        // Etapes d'un tour, appelees par Qt (la console continue d'utiliser jouerTour)
        bool poserCarte(const Coup& c);         // false si le coup est interdit
        bool piocher(const ChoixPioche& choix); // false si cette source est vide
        virtual bool finirTour();               // fin de partie ? puis joueur suivant
        void terminerPartie() { calculerScoresFinaux(); }
		size_t calculerScoreFin(const Joueur& j, bool avecObjectifSecret) const;
		std::vector<const Joueur*> getGagnants() const;// plusieurs joueurs en cas d'egalite

		// LECTURE:
		const Jeu& getJeu() const { return jeu; }
		size_t getNbJoueurs() const { return joueurs.size(); }
		const Joueur& getJoueur(size_t i) const { return *joueurs.at(i); }
		const Joueur& getJoueurCourant() const { return *joueurs.at(joueurCourant); }
		size_t getIndiceJoueurCourant() const { return joueurCourant; }
		size_t getTour() const { return tour; }
		bool isFinDeclenchee() const { return finDeclenchee; }
		const std::vector<const CarteRessource*>& getCartesRessourceVisibles() const { return cartesRessourceVisibles; }
		const std::vector<const CarteDorure*>& getCartesDorureVisibles() const { return cartesDorureVisibles; }
		const std::vector<const CarteObjectif*>& getObjectifsCommuns() const { return objectifsCommuns; }

	protected:

		//Mise en place (appelees par distribuer(), dans cet ordre)
		void creerJoueurs();// par joueur : carte depart piochee, face choisie, Joueur cree
		void distribuerMains();// 2 cartes ressource + 1 carte dorure par joueur
		void initialiserCartesVisibles();// 2 ressource + 2 dorure face visible
		virtual ChoixPioche choixSourcePioche(const Pioche& pioche) const;
		void affichageObjectifsCommuns(ostream& os) const;
		int lireEntier(int min, int max) const;

		void distribuerObjectifs();// 2 objectifs communs ; par joueur : 2 piochees, 1 gardee (secret), l'autre au fond de la pioche
		size_t affichageCoupsPossibles(const CartePlacement& c, const Face& f, const Joueur& j) const;
		//Tour d'un joueur : poser 1 carte puis piocher 1 carte
		void jouerTourJoueur(Joueur& j);
		bool coupValide(const Joueur& j, const Coup& c) const;// emplacement (Plateau) + cout de pose si carte dorure
		void appliquerCoup(Joueur& j, const Coup& c);// pose la carte et ajoute ses points au score
		bool sourceDisponible(const ChoixPioche& choix) const;// pioche non vide / carte visible presente
		const CartePlacement& piocherCarte(const ChoixPioche& choix);// si visible: remplacee par une cachee du meme type

		//Decisions du joueur
		virtual Face choisirFaceDepart(const std::string& nom, const CarteDepart& carte) const;
		virtual const CarteObjectif& choisirObjectifSecret(const std::string& nom, const CarteObjectif& a, const CarteObjectif& b) const;
		virtual Coup choisirCoup(const Joueur& j) const;
		virtual ChoixPioche choisirPioche(const Joueur& j) const;
		void calculerScoresFinaux();
		//Truc pour avancer la partie
		void passerAuJoueurSuivant();// joueurCourant + 1 ; tour + 1 apres le dernier joueur
		void majFinDePartie();// a appeler apres chaque tour de joueur ! : declenche la fin
		bool piochesEpuisees() const;// pioches ressource ET dorure vides
bool plusDeCartesAPrendre() const;// regle FR : pioches vides ET plus de carte visible -> declenche la fin
bool peutPoser(const Joueur& j) const;// au moins une carte de la main a un emplacement
bool tourComplet() const;
		virtual void afficherResultats() const;
		// Etat propre a un mode de jeu, ajoute a la sauvegarde : rien par defaut, l'IA en solo
		virtual void sauvegarderIA(std::ostream&) const {}
		virtual void chargerIA(std::istream&) {}

		void menuInformations(const Joueur& j) const;


	};


	class ManagerMulti : public Manager {
	public:
		explicit ManagerMulti(const std::vector<std::string>& noms);    // 2 a 4 joueurs, sinon ManagerException
		void jouerTour() override;
	};


	class ManagerSolo : public Manager {
private:
    IA* ia;// Tybor : cree et detruit par ManagerSolo (composition)

protected:
    void mettreEnPlaceTybor();// cartes de depart de Tybor (couleurs differentes)
    ColonneTybor creerColonne(size_t k) const;// cartes visibles de la colonne k (0 = gauche, 1 = droite)
    bool correspondObjectif(const CarteDorure& d) const;// la Dorure correspond a un objectif commun ?
    void appliquerMouvementTybor(MouvementTybor m, size_t k);// retire la carte choisie par Tybor
    void afficherResultats() const override;// le joueur contre Tybor
    void sauvegarderIA(std::ostream& f) const override { ia->sauvegarder(f); }
    void chargerIA(std::istream& f) override { ia->charger(f); }

public:
    explicit ManagerSolo(const std::string& nom, Difficulte d = Difficulte::Normal);
    ~ManagerSolo() override;
    void distribuer() override;// mise en place de Tybor + Manager::distribuer()
    void jouerTour() override;// tour du joueur puis tour de Tybor
    void jouerTourTybor();// tour de Tybor seul (Qt l'appelle apres le tour du joueur)
    bool finirTour() override;// en solo, Tybor joue apres le joueur
    bool verifierFinPartie() const override;// le score de Tybor compte aussi
    const IA& getIA() const { return *ia; }
bool joueurGagne() const;// regle solo : le joueur gagne s'il a strictement plus de points que Tybor
};

}

#endif
