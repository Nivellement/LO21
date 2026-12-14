#include "pioche.h"

const Codex::Carte& Pioche::piocher() {
    if(estVide()){
        throw PiocheException("La pioche est vide, on ne peut plus piocher de cartes !!! \n");
    }
    const Codex::Carte* c = cartes.back();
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

    const Codex::Carte* c = cartes.back();
    c->afficherVerso(f);

}

void Pioche::remettreAuFond(const Carte* c) {
    cartes.insert(cartes.begin(), c);
}

