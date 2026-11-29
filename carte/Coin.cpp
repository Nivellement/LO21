#include "Coin.h"

using namespace Codex;

void CoinHG::print(std::ostream& f) const {
    f << "┌ " << "AFFICHER LA RESSOURCE/OBJET"; //Il faut qu'on cree un affichage pour ressource/objet
}

void CoinBG::print(std::ostream& f) const {
    f << "└ " << " ";
}

void CoinHD::print(std::ostream& f) const {
    f << " " << "┐";
}

void CoinBD::print(std::ostream& f) const {
    f << " " << "┘";

}

void Milieu::print(std::ostream& f) const {
    f << "| " << "R/O" << " |";
}



