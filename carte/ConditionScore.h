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
    //class ConditionScoreDispositionCouleurs : public ConditionScore {
    class ConditionScoreMotif : public ConditionScore {
    private:
        // Principe : on cherche à identifier une sous-matrice respectant les mêmes couleurs
        // On cherchera les cartes formant les extremités de ces motifs, elles seront marquées par un compteur = 1
        //vector<vector<Couleur>> matriceCouleurs;
        std::vector<array<size_t, 2>> indicesMotif;
        vector<Couleur> couleurs;

    public:
        /*ConditionScoreDispositionCouleurs(size_t pts, const vector<vector<Couleur>>& motif_couleurs) : ConditionScore(pts), matriceCouleurs(motif_couleurs) {}
        std::size_t calculerPoints(const Plateau& plateau) const override;
        */
        ConditionScoreMotif(size_t pts, const std::vector<array<size_t, 2>>& im, const vector<Couleur>& c) : ConditionScore(pts), indicesMotif {im}, couleurs(c) {
            if (im.size() != couleurs.size()) { //On souhaite avoir les deux vector de meme taille
                throw ConditionScoreException("On ne peut avoir le vector indicesMotif et couleur qui ne soient pas de la meme taille");
            }
        }
        std::size_t calculerPoints(const Plateau& plateau) const override;

    protected :
        bool verifConditionMotif(const Plateau& plateau, const size_t& i, const size_t& j) const;

        // Cette methode va nous permettre d'eviter que l'on compte des motifs en trop
        // Exemple : avoir une diag de 3 cartes de couleur bleu -> si c'est pas verifier si on une suite de 4 cartes en diag de la bonne couleur
        // la condition sera verifie 2 fois au lieu de 1 fois (car dans ces 4 cartes en diag on peut trouver deux fois le motif)
        // il faut donc faire attention a bien verifier que une carte ne soit pas considerer dans deux motifs
        // On va donc faire une matrice pour savoir combien de fois une carte est implique dans des motifs. Seuls celles qui apparaissent une fois dans
        // le motif sera considere pour le comptage de points
        vector<vector<size_t>> matriceOccCarteDansMotif(const Plateau& plateau) const;

    };

}

#endif

