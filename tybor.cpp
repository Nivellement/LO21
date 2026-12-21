#include "tybor.h"

namespace Codex {

    Tybor::Tybor(Difficulte d)
        : difficulte(d), cartes(), score(0), initialise(false)
    {
        if (difficulte == Difficulte::Difficile)
            score = SCORE_DEPART_DIFFICILE;
    }

    std::size_t Tybor::getNbCartesDepart() const {
        if (difficulte == Difficulte::Facile)
            return 2;
        return 4;
    }

    void Tybor::initialiser(const std::vector<Couleur>& couleursDepart) {
        if (initialise)
            throw TyborException("Tybor est deja initialise");
        if (couleursDepart.size() != getNbCartesDepart())
            throw TyborException("Nombre de cartes de depart incorrect");

        // Les cartes de depart doivent avoir des couleurs differentes.
        for (std::size_t i = 0; i < couleursDepart.size(); i++) {
            if (!couleurValide(couleursDepart[i]))
                throw TyborException("Couleur de depart invalide");

            for (std::size_t j = 0; j < i; j++) {
                if (couleursDepart[i] == couleursDepart[j])
                    throw TyborException("Deux cartes ont la meme couleur");
            }
        }
        cartes = couleursDepart;
        initialise = true;
    }

    std::size_t Tybor::getNbRessources(RessourceType r) const {
        std::size_t nb = 0;
        for (Couleur c : cartes) {
            if (ressourceDeCouleur(c) == r)
                nb++;
        }
        return nb;
    }

    bool Tybor::aLesRessources(const std::vector<RessourceType>& ressourcesExigees) const {
        const RessourceType types[4] = { RessourceType::Ch, RessourceType::Feuille,
                                         RessourceType::Loup, RessourceType::Insecte };

        // On compte les quantites demandees, car une ressource peut apparaitre plusieurs fois.
        for (RessourceType type : types) {
            std::size_t besoin = 0;
            for (RessourceType r : ressourcesExigees) {
                if (r == type)
                    besoin++;
            }
            if (getNbRessources(type) < besoin)
                return false;
        }
        return true;
    }

    MouvementTybor Tybor::choisirMouvement(const ColonneTybor& c) const {
        if (c.aDorure()) {
            // Priorite 1 : marquer les points si Tybor a assez de ressources.
            if (aLesRessources(c.getCoutDorure()))
                return MouvementTybor::ValiderDorure;

            // Priorite 2 : prendre la Dorure si elle vaut 5 points ou correspond a un objectif.
            if (c.getPointsDorure() == 5 || c.dorureCorrespondObjectif())
                return MouvementTybor::PrendreDorure;
        }
        // Priorite 3 : prendre la carte Ressource.
        if (c.aRessource())
            return MouvementTybor::PrendreRessource;

        // Cas des pioches vides : choix retenu pour ne pas bloquer la partie.
        if (c.aDorure())
            return MouvementTybor::PrendreDorure;
        return MouvementTybor::Aucun;
    }

    void Tybor::appliquerMouvement(const ColonneTybor& c, MouvementTybor m) {
        switch (m) {
            case MouvementTybor::ValiderDorure:
                score += c.getPointsDorure(); // le chiffre imprime, sans points speciaux
                break;
            case MouvementTybor::PrendreDorure:
                cartes.push_back(c.getCouleurDorure());
                break;
            case MouvementTybor::PrendreRessource:
                cartes.push_back(c.getCouleurRessource());
                break;
            case MouvementTybor::Aucun:
                break;
        }
    }

    TourTybor Tybor::jouerTour(const ColonneTybor& gauche, const ColonneTybor& droite) {
        if (!initialise)
            throw TyborException("Tybor doit etre initialise avant de jouer");

        TourTybor tour = { MouvementTybor::Aucun, MouvementTybor::Aucun };

        // On commence a gauche : la ressource gagnee peut servir tout de suite a droite.
        tour.gauche = choisirMouvement(gauche);
        appliquerMouvement(gauche, tour.gauche);
        tour.droite = choisirMouvement(droite);
        appliquerMouvement(droite, tour.droite);

        return tour;
    }

    void Tybor::afficher(std::ostream& f) const {
        const Couleur couleurs[4] = { Couleur::Rouge, Couleur::Vert, Couleur::Bleu, Couleur::Violet };
        const char* noms[4] = { "Rouge  (champignon)", "Vert   (vegetal)   ",
                                "Bleu   (animal)    ", "Violet (insecte)   " };

        f << "Tybor : " << score << " point(s)\n";
        for (std::size_t i = 0; i < 4; i++)
            f << "  " << noms[i] << " : " << getNbRessources(ressourceDeCouleur(couleurs[i])) << "\n";
    }

    // Une ligne : "tybor difficulte score nbCartes couleur..." (enums ecrits comme des entiers)
    void Tybor::sauvegarder(std::ostream& f) const {
        f << "tybor " << static_cast<int>(difficulte) << ' ' << score << ' ' << cartes.size();
        for (Couleur c : cartes)
            f << ' ' << static_cast<int>(c);
        f << '\n';
    }

    void Tybor::charger(std::istream& f) {
        std::string etiquette;
        int d = 0;
        std::size_t nb = 0;
        f >> etiquette >> d >> score >> nb;
        difficulte = static_cast<Difficulte>(d);
        cartes.clear();
        for (std::size_t k = 0; k < nb && f; k++) {
            int c = 0;
            f >> c;
            cartes.push_back(static_cast<Couleur>(c));
        }
        initialise = true;// la mise en place a deja eu lieu dans la partie sauvegardee
    }
}
