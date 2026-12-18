//
// Created by hans on 14/12/2026.
//
#include "jeu.h"
vector<const CarteRessource*> Jeu::getCartesRessource() const {
    vector<const CarteRessource*> v;
    for (auto c : cartesRessource) {
        v.push_back(c);
    }

    return v;
}
vector<const CarteDorure*> Jeu::getCartesDorure() const {
    vector<const CarteDorure*> v;
    for (auto c : cartesDorure) {
        v.push_back(c);
    }

    return v;
}

vector<const CarteDepart*> Jeu::getCartesDepart() const {
    vector<const CarteDepart*> v;
    for (auto c : cartesDepart) {
        v.push_back(c);
    }

    return v;
}

vector<const CarteObjectif*> Jeu::getCartesObjectif() const {
    vector<const CarteObjectif*> v;
    for (auto c : cartesObjectif) {
        v.push_back(c);
    }

    return v;
}