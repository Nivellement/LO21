#include "CarteObjectif.h"


CarteObjectif::CarteObjectif(
    int i,
    const Codex::ConditionScore* condition) : Carte(i), conditionScore(condition) {}

void CarteObjectif::afficherRecto(std::ostream& f) const {
    f << "Objectif " << getId() << " (";
    f << "), " << "REFLECHIR A L'AFFICHAGE DE CARTEOBJECTIF" << " points";
}

ostream& operator<<(ostream& f, const CarteObjectif& co) {
    f << "Recto : "; co.afficherRecto(f);
    f << "\t" <<"Verso : "; co.afficherVerso(f);

    return f;
}


