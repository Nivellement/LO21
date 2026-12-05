#include "pioche.h"

const Codex::Carte& Pioche::piocher() {
    if(estVide()){
        throw PiocheException("La pioche est vide, on ne peut plus piocher de cartes !!! \n");
    }
    Codex::Carte* c = cartes.back();
    cartes.pop_back();  

    return *c;
}

void Pioche::afficher(ostream& f) const {
    /*
     * Pour rappel, l'affichage d'une pioche est assez special :
     * On affiche 2 cartes face recto (face avec les ressources dans les coins)
     * Et evidement on voit le verso de la carte en haut de la pioche
     * qui est du coup l'avant-avant derniere carte de la pioche car on considere que les 2 posee face visible
     * font encore partie de la pioche.
     */
    if (estVide()) {
        f << "************************** La pioche est vide. **************************\n";
        return;
    }

    const size_t nb = std::min<size_t>(cartes.size(), 3);
    for (size_t i = 1; i <= nb; ++i) {
        if (i != nb) {
            const Codex::Carte* c = cartes[cartes.size()- i];
            if (c != nullptr) {
                c->afficherRecto(f);
            } else {c->afficherVerso(f);}    //On affiche le recto de la carte
        }
        if (i > 1) f << "\t";
    }
}



