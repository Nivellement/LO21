#ifndef TYBOR_H_INCLUDED
#define TYBOR_H_INCLUDED

#include <cstddef>
#include <iostream>
#include <vector>
#include "iA.h"

namespace Codex {

    class Tybor : public IA {
    private:
        Difficulte difficulte;
        std::vector<Couleur> cartes; // couleurs des cartes que Tybor garde verso visible
        std::size_t score;
        bool initialise;

        static const std::size_t SCORE_DEPART_DIFFICILE = 4;

        bool aLesRessources(const std::vector<RessourceType>& ressourcesExigees) const;
        MouvementTybor choisirMouvement(const ColonneTybor& c) const;
        void appliquerMouvement(const ColonneTybor& c, MouvementTybor m);

    public:
        explicit Tybor(Difficulte d = Difficulte::Normal);

        void initialiser(const std::vector<Couleur>& couleursDepart) override;
        std::size_t getNbCartesDepart() const override;
        TourTybor jouerTour(const ColonneTybor& gauche, const ColonneTybor& droite) override;

        std::size_t getScore() const override { return score; }
        std::size_t getNbRessources(RessourceType r) const;
        std::size_t getNbCartes() const { return cartes.size(); }
        Difficulte getDifficulte() const { return difficulte; }
        bool estInitialise() const { return initialise; }
        void afficher(std::ostream& f) const override;
        void sauvegarder(std::ostream& f) const override;// difficulte, score, couleurs des cartes
        void charger(std::istream& f) override;
    };
}

#endif
