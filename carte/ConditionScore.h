#ifndef CONDITIONSCORE_H
#define CONDITIONSCORE_H

#include <cstddef>
#include "plateau.h"
#include "Coin.h"
namespace Codex {


    class ConditionScore {
    protected:
        size_t coeff_points;
    public:
        virtual ~ConditionScore() = default;
        ConditionScore(size_t pts) : coeff_points(pts) {}
        virtual std::size_t calculerPoints(const Plateau& plateau) const = 0;
    };


    // Points direct
    class ConditionScoreDirect : public ConditionScore {
    public:
        ConditionScoreDirect(size_t pts) : ConditionScore(pts) {}
        std::size_t calculerPoints(const Plateau& plateau) const override {return coeff_points;};
    };


    // Points par combinaisons de ressources
    class ConditionScoreRessource : public ConditionScore {
    private:
        std::vector<RessourceType> ressources;
    public:
        ConditionScoreRessource(size_t pts, const std::vector<RessourceType>& res) : ConditionScore(pts), ressources(res) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
        std::vector<RessourceType> getConditionRessource() const {return ressources;};
    };

    // Points par nombre de cartes recouvertes
    class ConditionScoreRecouvrement : public ConditionScore {
    public:
        ConditionScoreRecouvrement(size_t pts=2) : ConditionScore(pts) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
    };


    // Points pour chaque motif de couleur construit sur le plateau
    class ConditionScoreDispositionCouleurs : public ConditionScore {
    private:
        // Principe : on cherche à identifier une sous-matrice respectant les mêmes couleurs
        // On cherchera les cartes formant les extremités de ces motifs, elles seront marquées par un compteur = 1
        vector<vector<Couleur>> matriceCouleurs;

    public:
        ConditionScoreDispositionCouleurs(size_t pts, const vector<vector<Couleur>>& motif_couleurs) : ConditionScore(pts), matriceCouleurs(motif_couleurs) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
    };

}

#endif

