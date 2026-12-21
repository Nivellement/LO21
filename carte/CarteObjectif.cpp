#include "CarteObjectif.h"
#include <iomanip>

CarteObjectif::CarteObjectif(
    int i,
    const Codex::ConditionScore* condition) : Carte(i), conditionScore(condition) {}

void CarteObjectif::afficherRecto(std::ostream& f) const {
    ostringstream pts;
    pts << " " << getPoint() << " pts";

    f << "┌        ┐\n";
    f << "|" << left << setw(8) << pts.str() << right << "|\n";   // pas d'ANSI ici : setw est fiable
    conditionScore->afficher(f);                                  // 3 lignes
    f << "└        ┘";
}

ostream& operator<<(ostream& f, const CarteObjectif& co) {
    f << "Recto : \n"; co.afficherRecto(f);
    //f << "\n" <<"Verso : "; co.afficherVerso(f); //Normalement il y a aucun besoin d'afficher le verso d'une carteObjectif

    return f;
}


