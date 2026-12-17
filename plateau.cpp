//
// Created by hans on 17/11/2026.
//

#include "plateau.h"


Plateau::Plateau(Codex::CarteDepart& cd, const Face f) : matrice{} { //matrice{} permet normalement de mettre toutes les cases a Nullptr
    if (f == Face::Verso) {
        matrice[50][50] = &(cd.getCoin(Position::M, Face::Verso));
        matrice[49][49] = &(cd.getCoin(Position::HG, Face::Verso));
        matrice[49][51] = &(cd.getCoin(Position::HD, Face::Verso));
        matrice[51][49] = &(cd.getCoin(Position::BG, Face::Verso));
        matrice[51][51] = &(cd.getCoin(Position::BD, Face::Verso));
    }
    else {
        matrice[50][50] = &(cd.getCoin(Position::M, Face::Recto));
        matrice[49][49] = &(cd.getCoin(Position::HG, Face::Recto));
        matrice[49][51] = &(cd.getCoin(Position::HD, Face::Recto));
        matrice[51][49] = &(cd.getCoin(Position::BG, Face::Recto));
        matrice[51][51] = &(cd.getCoin(Position::BD, Face::Recto));
    }
}

bool Plateau::verifInsereHG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const{
    if (matrice[i][j] == nullptr) {
        throw Codex::CarteException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i-2][j] == nullptr && matrice[i-2][j-2] == nullptr && matrice[i][j-2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i-2][j])->getRessource() == RessourceType::Vide &&
            (matrice[i-2][j-2])->getRessource() == RessourceType::Vide &&
            (matrice[i][j-2])->getRessource() == RessourceType::Vide &&
            cAjouter.getCoin(Position::BD, f).getRessource() != RessourceType::NaN)
        {
            return true;
        }

    return false;
}

bool Plateau::verifInsereHD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const{
    if (matrice[i][j] == nullptr) {
        throw Codex::CarteException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i-2][j] == nullptr && matrice[i-2][j+2] == nullptr && matrice[i][j+2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i-2][j])->getRessource() == RessourceType::Vide &&
        (matrice[i-2][j+2])->getRessource() == RessourceType::Vide &&
        (matrice[i][j+2])->getRessource() == RessourceType::Vide &&
        cAjouter.getCoin(Position::BG, f).getRessource() != RessourceType::NaN) {
        return true;
        }
    return false;
}

bool Plateau::verifInsereBG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const{
    if (matrice[i][j] == nullptr) {
        throw Codex::CarteException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i+2][j] == nullptr && matrice[i-2][j-2] == nullptr && matrice[i][j-2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i+2][j])->getRessource() == RessourceType::Vide &&
        (matrice[i+2][j-2])->getRessource() == RessourceType::Vide &&
        (matrice[i][j-2])->getRessource() == RessourceType::Vide &&
        cAjouter.getCoin(Position::HD, f).getRessource() != RessourceType::NaN) {
        return true;
        }
    return false;
}

bool Plateau::verifInsereBD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const{
    //IL NE FAUT PAS OUBLIER DE VERIFER SI UN COIN NE RECOUVRE PAS DEJA LE COIN
    if (matrice[i][j] == nullptr) {
        throw Codex::CarteException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i+2][j] == nullptr && matrice[i+2][j+2] == nullptr && matrice[i][j+2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i+2][j])->getRessource() == RessourceType::Vide &&
        (matrice[i+2][j+2])->getRessource() == RessourceType::Vide &&
        (matrice[i][j+2])->getRessource() == RessourceType::Vide &&
        cAjouter.getCoin(Position::HG, f).getRessource() != RessourceType::NaN) {
        return true;
        }
    return false;
}
bool Plateau::peutAjouterCarte(Codex::CartePlacement& cd, const Face f, const size_t& i, const size_t& j) const{
    if (i > 100 || j > 100) {
        throw Codex::CarteException("Index incorrect pour ajouter une carte dans un plateau\n");
    }

    const Codex::Coin* c = matrice[i][j];
    if (c != nullptr) {
        const RessourceType r = c->getRessource();
        if (r == RessourceType::Vide) {
            if (dynamic_cast<const Codex::CoinHG*>(c)) { //pointeur nul (nullptr) → false
                //pointeur non nul (n'importe quelle adresse valide) → true
                return verifInsereHG(cd, f, i, j);
            }
            else if (dynamic_cast<const Codex::CoinHD*>(c)) {
                return verifInsereHD(cd, f, i, j);
            }
            else if (dynamic_cast<const Codex::CoinBG*>(c)) {
                return verifInsereBG(cd, f, i, j);
            }
            else if (dynamic_cast<const Codex::CoinBD*>(c)) {
                return verifInsereBD(cd, f, i, j);
            }
        }
    }
    return false;
}

/*
 *REMARQUE METHODE insererHG/HD/BG/BD() :
 * - Est ce qu'il serait bien de faire en sorte que cette methode ne soit appelable uniquement depuis ajouterCarte ?
 * Cela eviterait qu'on se trompe a l'utiliser en dehors du cadre prevu + si prof fait des verifs ca pourrait etre une faille potentielle
*/
void Plateau::insererHG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    matrice[i][j] = &(c.getCoin(Position::BD, f)); //En effet on va bien mettre la coin BD de la nouvelle carte
    //a l'emplacement HG de la carte sur laquelle on pose la nouvelle

    matrice[i][j-2] = &(c.getCoin(Position::BG, f));
    matrice[i-2][j] = &(c.getCoin(Position::HD, f));
    matrice[i-2][j-2] = &(c.getCoin(Position::HG, f));
}

void Plateau::insererHD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    matrice[i][j] = &(c.getCoin(Position::BG, f));
    matrice[i][j+2] = &(c.getCoin(Position::BD, f));
    matrice[i-2][j+2] = &(c.getCoin(Position::HD, f));
    matrice[i-2][j] = &(c.getCoin(Position::HG, f));
}

void Plateau::insererBG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    matrice[i][j] = &(c.getCoin(Position::HD, f));
    matrice[i][j-2] = &(c.getCoin(Position::HG, f));
    matrice[i+2][j] = &(c.getCoin(Position::BD, f));
    matrice[i+2][j-2] = &(c.getCoin(Position::BG, f));
}

void Plateau::insererBD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    matrice[i][j] = &(c.getCoin(Position::HG, f));
    matrice[i][j+2] = &(c.getCoin(Position::HD, f));
    matrice[i+2][j] = &(c.getCoin(Position::BG, f));
    matrice[i+2][j+2] = &(c.getCoin(Position::BD, f));
}


void Plateau::ajouterCarte(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    const Codex::Coin* coin = matrice[i][j];
    if (peutAjouterCarte(c, f, i, j)) {
        if (dynamic_cast<const Codex::CoinHG*>(coin)) {
            insererHG(c, f, i, j);
        }
        if (dynamic_cast<const Codex::CoinHD*>(coin)) {
            insererHD(c, f, i, j);
        }
        if (dynamic_cast<const Codex::CoinBG*>(coin)) {
            insererBG(c, f, i, j);
        }
        if (dynamic_cast<const Codex::CoinBD*>(coin)) {
            insererBD(c, f, i, j);
        }
    }
}

void Plateau::afficher(std::ostream& f) const {
    for (auto& i : matrice) {
        for (auto& j : i) {
            if (j != nullptr) { j->print(f);}
            else f << "     ";
        }
        f << '\n';
    }

}

// Ajout
size_t Plateau::getQuantiteRessource(RessourceType targetRessource) const {
    return ressourcesDispo[getIndiceRessource(targetRessource)];
}
