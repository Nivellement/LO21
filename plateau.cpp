//
// Created by hans on 17/11/2026.
//

#include "plateau.h"

/*
 *Pour eviter de refaire les memes verifs dans ajouterCarte() la mise a jour des ressources se fera dans
 *verifInsereHG/HD/....
 */

Plateau::Plateau(const Codex::CarteDepart& cd, const Face f) : matrice{}, ressourceDisponible{} { //matrice{} permet normalement de mettre toutes les cases a Nullptr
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
void Plateau::mettreAjourRessourceDispo(const RessourceType& rAjout, const size_t i,  const size_t j) {
    switch (rAjout) {
        case RessourceType::Ch : ressourceDisponible[0]++; break;
        case RessourceType::Insecte : ressourceDisponible[1]++; break;
        case RessourceType::Loup : ressourceDisponible[2]++; break;
        case RessourceType::Feuille : ressourceDisponible[3]++; break;
        case RessourceType::Manuscrit : ressourceDisponible[4]++; break;
        case RessourceType::Encrier : ressourceDisponible[5]++; break;
        case RessourceType::Plume : ressourceDisponible[6]++; break;
        default : break;
    }

    if (matrice[i][j] == nullptr) { //Le nouveau coin ne recouvre rien : rien a enlever
        return;
    }
    const RessourceType& rEnleve = matrice[i][j]->getRessource();

    switch (rEnleve) {
        case RessourceType::Ch : ressourceDisponible[0]--; break;
        case RessourceType::Insecte : ressourceDisponible[1]--; break;
        case RessourceType::Loup : ressourceDisponible[2]--; break;
        case RessourceType::Feuille : ressourceDisponible[3]--; break;
        case RessourceType::Manuscrit : ressourceDisponible[4]--; break;
        case RessourceType::Encrier : ressourceDisponible[5]--; break;
        case RessourceType::Plume : ressourceDisponible[6]--; break;
        default : break;
    }
}
bool Plateau::verifInsereHG(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const{
    if (matrice[i][j] == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i-2][j] == nullptr && matrice[i-2][j-2] == nullptr && matrice[i][j-2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i-2][j] == nullptr || matrice[i-2][j]->getRessource() != RessourceType::NaN) &&
        (matrice[i-2][j-2] == nullptr || matrice[i-2][j-2]->getRessource() != RessourceType::NaN) &&
        (matrice[i][j-2] == nullptr || matrice[i][j-2]->getRessource() != RessourceType::NaN) &&
        cAjouter.getCoin(Position::BD, f).getRessource() != RessourceType::NaN)
        {
            return true;
        }

    return false;
}

bool Plateau::verifInsereHD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    if (matrice[i][j] == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i-2][j] == nullptr && matrice[i-2][j+2] == nullptr && matrice[i][j+2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i-2][j] == nullptr || matrice[i-2][j]->getRessource() != RessourceType::NaN) &&
        (matrice[i-2][j+2] == nullptr || matrice[i-2][j+2]->getRessource() != RessourceType::NaN) &&
        (matrice[i][j+2] == nullptr || matrice[i][j+2]->getRessource() != RessourceType::NaN) &&
        cAjouter.getCoin(Position::BG, f).getRessource() != RessourceType::NaN) {

        return true;
        }
    return false;
}

bool Plateau::verifInsereBG(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    if (matrice[i][j] == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i+2][j] == nullptr && matrice[i+2][j-2] == nullptr && matrice[i][j-2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i+2][j] == nullptr || matrice[i+2][j]->getRessource() != RessourceType::NaN) &&
        (matrice[i+2][j-2] == nullptr || matrice[i+2][j-2]->getRessource() != RessourceType::NaN) &&
        (matrice[i][j-2] == nullptr || matrice[i][j-2]->getRessource() != RessourceType::NaN) &&
        cAjouter.getCoin(Position::HD, f).getRessource() != RessourceType::NaN) {
        return true;
        }
    return false;
}

bool Plateau::verifInsereBD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    //IL NE FAUT PAS OUBLIER DE VERIFER SI UN COIN NE RECOUVRE PAS DEJA LE COIN
    if (matrice[i][j] == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (matrice[i+2][j] == nullptr && matrice[i+2][j+2] == nullptr && matrice[i][j+2] == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((matrice[i+2][j] == nullptr || matrice[i+2][j]->getRessource() != RessourceType::NaN) &&
        (matrice[i+2][j+2] == nullptr || matrice[i+2][j+2]->getRessource() != RessourceType::NaN) &&
        (matrice[i][j+2] == nullptr || matrice[i][j+2]->getRessource() != RessourceType::NaN) &&
        cAjouter.getCoin(Position::HG, f).getRessource() != RessourceType::NaN) {
        return true;
        }
    return false;
}
bool Plateau::verifConditionRessource(const vector<RessourceType>& r) const {
    size_t nbRessource[7] = {}; //nbRessource va contenir pour chaque ressource le nombre requis pour poser la carte (dorure)

    //Je cree un tableau pour savoir les ressources requises et lesquelles
    for (const auto& ressource : r) {
        switch (ressource) {
            case RessourceType::Ch : nbRessource[0]++; break;
            case RessourceType::Insecte : nbRessource[1]++; break;
            case RessourceType::Loup : nbRessource[2]++; break;
            case RessourceType::Feuille : nbRessource[3]++; break;
            case RessourceType::Manuscrit : nbRessource[4]++; break;
            case RessourceType::Encrier : nbRessource[5]++; break;
            case RessourceType::Plume : nbRessource[6]++; break;
            default: throw PlateauException("ERROR : On a une carteDorure dont la condition de pose n'est pas bonne (ressource vide ou NaN dans le vector Condition)");
        }
    }

    for (size_t i = 0; i < 7; i++) {
        if (ressourceDisponible[i] < nbRessource[i]) {
            return false;
        }
    }

    return true;

}

bool Plateau::peutAjouterCarte(const Codex::CartePlacement& cd, const Face f, const size_t& i, const size_t& j) const {
    if (i > 100 || j > 100) {
        throw Codex::CarteException("Index incorrect pour ajouter une carte dans un plateau\n");
    }

    if (dynamic_cast<const Codex::CarteDorure*>(&cd) != nullptr ) {
        const Codex::CarteDorure* carte_dorure = dynamic_cast<const Codex::CarteDorure*>(&cd);
        Codex::Condition cond = carte_dorure->getCondition();
        if (!(verifConditionRessource(cond.getRessources()))) { //Si on ne verifie pas les conditions de la carteDorure
            printf(" Vous ne pouvez pas poser cette carte dorure car votre plateau ne verifie pas la condition de la carte\n");
            return false;
        }
        //Si on a une CarteDorure on doit verifier la condition de la CarteDorure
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
void Plateau::insererHG(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {

    mettreAjourRessourceDispo((c.getCoin(Position::HG, f).getRessource()), i-2, j-2);
    mettreAjourRessourceDispo((c.getCoin(Position::HD, f).getRessource()), i-2, j);
    mettreAjourRessourceDispo((c.getCoin(Position::BG, f).getRessource()), i, j-2);
    mettreAjourRessourceDispo((c.getCoin(Position::BD, f).getRessource()), i, j);
    matrice[i][j] = &(c.getCoin(Position::BD, f)); //En effet on va bien mettre la coin BD de la nouvelle carte
    //a l'emplacement HG de la carte sur laquelle on pose la nouvelle

    matrice[i][j-2] = &(c.getCoin(Position::BG, f));
    matrice[i-2][j] = &(c.getCoin(Position::HD, f));
    matrice[i-2][j-2] = &(c.getCoin(Position::HG, f));

}

void Plateau::insererHD(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    mettreAjourRessourceDispo((c.getCoin(Position::HG, f).getRessource()), i-2, j);
    mettreAjourRessourceDispo((c.getCoin(Position::HD, f).getRessource()), i-2, j+2);
    mettreAjourRessourceDispo((c.getCoin(Position::BG, f).getRessource()), i, j);
    mettreAjourRessourceDispo((c.getCoin(Position::BD, f).getRessource()), i, j+2);
    matrice[i][j] = &(c.getCoin(Position::BG, f));
    matrice[i][j+2] = &(c.getCoin(Position::BD, f));
    matrice[i-2][j+2] = &(c.getCoin(Position::HD, f));
    matrice[i-2][j] = &(c.getCoin(Position::HG, f));
}

void Plateau::insererBG(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    mettreAjourRessourceDispo((c.getCoin(Position::HG, f).getRessource()), i, j-2);
    mettreAjourRessourceDispo((c.getCoin(Position::HD, f).getRessource()), i, j);
    mettreAjourRessourceDispo((c.getCoin(Position::BG, f).getRessource()), i+2, j-2);
    mettreAjourRessourceDispo((c.getCoin(Position::BD, f).getRessource()), i+2, j);

    matrice[i][j] = &(c.getCoin(Position::HD, f));
    matrice[i][j-2] = &(c.getCoin(Position::HG, f));
    matrice[i+2][j] = &(c.getCoin(Position::BD, f));
    matrice[i+2][j-2] = &(c.getCoin(Position::BG, f));
}

void Plateau::insererBD(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    mettreAjourRessourceDispo((c.getCoin(Position::HG, f).getRessource()), i, j);
    mettreAjourRessourceDispo((c.getCoin(Position::HD, f).getRessource()), i, j+2);
    mettreAjourRessourceDispo((c.getCoin(Position::BG, f).getRessource()), i+2, j);
    mettreAjourRessourceDispo((c.getCoin(Position::BD, f).getRessource()), i+2, j+2);

    matrice[i][j] = &(c.getCoin(Position::HG, f));
    matrice[i][j+2] = &(c.getCoin(Position::HD, f));
    matrice[i+2][j] = &(c.getCoin(Position::BG, f));
    matrice[i+2][j+2] = &(c.getCoin(Position::BD, f));
}


void Plateau::ajouterCarte(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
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

void Plateau::afficherRessources(std::ostream& os) const {
    static const char* noms[7] = {"Champignon", "Insecte", "Loup", "Feuille",
                                  "Manuscrit", "Encrier", "Plume"};
    for (size_t k = 0; k < 7; k++) os << noms[k] << " : " << ressourceDisponible[k] << "   ";
    os << '\n';
}