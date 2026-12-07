#include "player.h"

namespace Codex {

Joueur::Joueur(const std::string& n, const CarteDepart& depart, const Face face)
    : nom(n), score(0), objectifSecret(nullptr), plateau(depart, face) {
    // TODO (avec Hans) : initialiser plateau(depart, face).
    // Actuellement, Plateau attend une CarteDepart& non const,
    // alors que Manager transmet une const CarteDepart&.
    // On evite de contourner ce probleme avec const_cast.
    // -> il faut que Plateau prenne des const (getCoin const + matrice de const Coin*),
    //    puis remplacer plateau() par plateau(depart, face) ici.
}

const CartePlacement& Joueur::getCarteMain(std::size_t indice) const {
    if (indice >= mainCartes.size())
        throw JoueurException("Indice de carte invalide");
    return *mainCartes[indice];
}

void Joueur::ajouterCarteMain(const CartePlacement& carte) {
    if (mainCartes.size() >= TAILLE_MAIN)
        throw JoueurException("La main contient deja 3 cartes");
    mainCartes.push_back(&carte);
}

void Joueur::retirerCarteMain(std::size_t indice) {
    if (indice >= mainCartes.size())
        throw JoueurException("Indice de carte invalide");
    mainCartes.erase(mainCartes.begin() + indice);
}

const ::CarteObjectif& Joueur::getObjectifSecret() const {
    if (objectifSecret == nullptr)
        throw JoueurException("Pas encore d'objectif secret");
    return *objectifSecret;
}

void Joueur::afficher(std::ostream& f) const {
    f << nom << " (score : " << score << ")\n";
    f << "Main : " << mainCartes.size() << " carte(s)\n";
    for (std::size_t i = 0; i < mainCartes.size(); ++i) {
        f << "  " << i << " : carte " << mainCartes[i]->getId() << '\n';
        f << "Recto : "; mainCartes[0]->afficherRecto(f);
        f << "\t";
        f << "Verso : "; mainCartes[0]->afficherRecto(f);
        f << "\n\n";
        //Voir si l'affichage est Ok
    }
}

std::ostream& operator<<(std::ostream& f, const Joueur& j) {
    j.afficher(f);
    return f;
}

} // namespace Codex
