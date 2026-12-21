#ifndef CONDITIONSCORE_H
#define CONDITIONSCORE_H

#include <array>
#include <cstddef>
#include "plateau.h"
#include "Coin.h"
namespace Codex {

    class ConditionScoreException {
        string info;

    public:
        explicit ConditionScoreException(const string& i) : info(i){}
        const string& getInfo() const { return info;}
    };

    class ConditionScore {
    protected:
        size_t coeff_points;
    public:
        virtual ~ConditionScore() = default;
        ConditionScore(size_t pts) : coeff_points(pts) {}
        virtual std::size_t calculerPoints(const Plateau& plateau) const = 0;
        size_t getCoeffPoints() const {return coeff_points;}
        virtual ostream& afficher(ostream& f) const = 0;
    };


    // Points direct
    class ConditionScoreDirect : public ConditionScore {
    public:
        ConditionScoreDirect(size_t pts) : ConditionScore(pts) {}
        std::size_t calculerPoints(const Plateau& plateau) const override {return coeff_points;}
        ostream& afficher(ostream& f) const override;
    };


    // Points par combinaisons de ressources
    class ConditionScoreRessource : public ConditionScore {
    private:
        std::vector<RessourceType> ressources;
    public:
        ConditionScoreRessource(size_t pts, const std::vector<RessourceType>& res) : ConditionScore(pts), ressources(res) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
        std::vector<RessourceType> getConditionRessource() const {return ressources;}
        ostream& afficher(ostream& f) const override;

    };


    // Points par nombre de cartes recouvertes
    class ConditionScoreRecouvrement : public ConditionScore {
    public:
        ConditionScoreRecouvrement(size_t pts=2) : ConditionScore(pts) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
        ostream& afficher(ostream& f) const override;
    };


    // Points pour chaque motif de couleur construit sur le plateau
    //class ConditionScoreMotif : public ConditionScore {
    class ConditionScoreMotif : public ConditionScore {
private:
    // Principe : couleurs[0] = couleur de la 1ere carte du motif ; indicesMotif[k] = decalage (ligne, colonne)
    // dans la matrice du plateau entre le centre de la 1ere carte et celui de la carte k+1, de couleur couleurs[k+1].
    // Deux cartes en diagonale : decalage (2, 2) ; deux cartes l'une sous l'autre : (4, 0).
    std::vector<array<int, 2>> indicesMotif;
    vector<Couleur> couleurs;
    ostream& afficher(ostream& f) const override;

public:
    ConditionScoreMotif(size_t pts, const std::vector<array<int, 2>>& im, const vector<Couleur>& c) : ConditionScore(pts), indicesMotif {im}, couleurs(c) {
        if (couleurs.size() != indicesMotif.size() + 1)
            throw ConditionScoreException("Motif : il faut une couleur par carte (une de plus que de decalages)");
    }
    std::size_t calculerPoints(const Plateau& plateau) const override;

    const vector<Couleur>& getCouleurs() const { return couleurs; }

protected :
    // true si le motif est present en partant de la carte dont le centre est en (i, j).
    // On regarde les centres des cartes (cases Milieu) : un centre n'est jamais recouvert, contrairement aux coins.
    // Une carte deja utilisee pour un motif ne compte plus (une diagonale de 4 cartes = 1 seul motif, pas 2).
    bool motifPresent(const vector<vector<const Coin*>>& mat, size_t i, size_t j, vector<vector<bool>>& utilisee) const;
};

}

#endif

