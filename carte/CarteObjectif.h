    #ifndef CARTEOBJECTIF_H
#define CARTEOBJECTIF_H

#include "Carte.h"
#include "CarteObjectif.h"
#include "ConditionScore.h"

using namespace Codex;
/* Pas de necessite de garder un attribut TypeObjectif dans CarteObjectif
 * Ce qui definit si une carteObjectif est SECRET ou COMMUN est son appartenance ou non a un Joueur
enum class TypeObjectif {
    SECRET,
    COMMUN
};
*/
// Une carte Objectif n'est pas une carte a placer sur le plateau.
class CarteObjectif : public Carte {
private:
    const ConditionScore* conditionScore;

public:
    CarteObjectif(int i, const ConditionScore* condition);

    const ConditionScore* getConditionScore() const {
        return conditionScore;
    }



    size_t getPoint() const {
        return conditionScore->getCoeffPoints();
    }
    void afficherRecto(std::ostream& f) const override;
    void afficherVerso(std::ostream &f) const override {}

};

ostream& operator<<(ostream& f, const CarteObjectif& cd);

#endif
