#include "Coin.h"

using namespace Codex;

static const char* RESET = "\033[0m";

const char* ansi(const Couleur c) {
    switch (c) {
        case Couleur::Vert:  return "\033[32m";
        case Couleur::Rouge: return "\033[31m";
        case Couleur::Bleu:  return "\033[34m";
        case Couleur::Violet: return "\033[35m";
        default:             return "\033[90m";   // gris pour NaN
    }
}

/* A enlever si le code marche

*char symbole() {
    if (aObjet()) {
        return objet->getNom();
    }

    switch (ressource) {
        case RessourceType::Ch : return 'C';
        case RessourceType::Pap : return 'P';
        case RessourceType::Loup : return 'L';
        case RessourceType::Vide : return ' ';
        default: return 'X';
    }
}

*/

// Toutes les cellules font 5 caractères visibles
void CoinHG::print(std::ostream& f) const {
    f << "┌ " << ansi(couleur) << symbole(ressource) << RESET << "  ";
}
void CoinHD::print(std::ostream& f) const {
    f << "  " << ansi(couleur) << symbole(ressource) << RESET << " ┐";
}
void CoinBG::print(std::ostream& f) const {
    f << "└ " << ansi(couleur) << symbole(ressource) << RESET << "  ";
}
void CoinBD::print(std::ostream& f) const {
    f << "  " << ansi(couleur) << symbole(ressource) << RESET << " ┘";
}
void Milieu::print(std::ostream& f) const {
    f << " │ " << ansi(couleur);
    if (estVide()) f << "█";        // bloc coloré pour montrer la couleur
    else           f << symbole(ressource);
    f << RESET << " │";
}


