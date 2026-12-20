#include "pioche.h"
#include <algorithm>
#include <random>

const Codex::Carte& Pioche::piocher() {
    if(estVide()){
        throw PiocheException("La pioche est vide, on ne peut plus piocher de cartes !!! \n");
    }
    const Codex::Carte* c = cartes.back();
    cartes.pop_back();

    return *c;
}

void Pioche::afficher(ostream& f) const {
    //Les 2 cartes visibles ne sont plus dans la pioche (Manager les range dans cartesRessourceVisibles / cartesDorureVisibles),
    //donc on affiche juste le nombre de cartes restantes et le dos de la carte du dessus
    if (estVide()) {
        f << "************************** La pioche est vide. **************************\n";
        return;
    }
    f << cartes.size() << " carte(s) restante(s). Dessus de la pioche :\n";
    cartes.back()->afficherVerso(f);
    f << "\n";
}

void Pioche::remettreAuFond(const Carte* c) {
    cartes.insert(cartes.begin(), c);
}

void Pioche::melanger() {
    static std::mt19937 generateur(std::random_device{}());
    std::shuffle(cartes.begin(), cartes.end(), generateur);
}
