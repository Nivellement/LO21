//
// Created by hans on 17/11/2026.
//

#include "plateau.h"
#include <iomanip>
#include "Carte.h"

/*
 *Pour eviter de refaire les memes verifs dans ajouterCarte() la mise a jour des ressources se fera dans
 *verifInsereHG/HD/....
 */

Plateau::Plateau(const Codex::CarteDepart& cd, const Face f)
: matrice(3, vector<const Codex::Coin*>(3, nullptr)),nbCoinsRecouvertsLastMove(0), ressourceDisponible{0, 0, 0, 0, 0, 0, 0}
 { //On commence avec une matrice 3x3 remplie de nullptr

    //Les ressources de la carte de depart comptent aussi (on les compte AVANT de remplir les cases, comme dans les inserer)
    mettreAjourRessourceDispo(cd.getCoin(Position::HG, f).getRessource(), 0, 0);
    mettreAjourRessourceDispo(cd.getCoin(Position::HD, f).getRessource(), 0, 2);
    mettreAjourRessourceDispo(cd.getCoin(Position::BG, f).getRessource(), 2, 0);
    mettreAjourRessourceDispo(cd.getCoin(Position::BD, f).getRessource(), 2, 2);
    for (const auto& m : cd.getMilieux(f)) { //Jusqu'a 3 ressources au centre
        mettreAjourRessourceDispo(m.getRessource(), 1, 1);
    }
    matrice[1][1] = &(cd.getCoin(Position::M, f));
    matrice[0][0] = &(cd.getCoin(Position::HG, f));
    matrice[0][2] = &(cd.getCoin(Position::HD, f));
    matrice[2][0] = &(cd.getCoin(Position::BG, f));
    matrice[2][2] = &(cd.getCoin(Position::BD, f));
}

const Codex::Coin* Plateau::getCase(const size_t i, const size_t j) const {
    //Si i ou j vaut "-1" ou "-2" (size_t donc tres grand nombre), on est aussi en dehors
    if (i >= matrice.size() || j >= matrice[i].size()) {
        return nullptr;
    }
    return matrice[i][j];
}

void Plateau::agrandir(size_t& i, size_t& j) {
    //Lignes en haut
    if (i < 2) {
        const size_t nb = 2 - i;
        matrice.insert(matrice.begin(), nb, vector<const Codex::Coin*>(matrice[0].size(), nullptr));
        i += nb; //Tout descend de nb lignes
    }
    //Lignes en bas
    if (i + 2 >= matrice.size()) {
        const size_t nb = i + 3 - matrice.size();
        for (size_t k = 0; k < nb; k++) {
            matrice.push_back(vector<const Codex::Coin*>(matrice[0].size(), nullptr));
        }
    }
    //Colonnes a gauche (sur chaque ligne pour que la matrice reste rectangulaire)
    if (j < 2) {
        const size_t nb = 2 - j;
        for (auto& ligne : matrice) {
            ligne.insert(ligne.begin(), nb, nullptr);
        }
        j += nb; //Tout se decale de nb colonnes
    }
    //Colonnes a droite
    if (j + 2 >= matrice[0].size()) {
        const size_t nb = j + 3 - matrice[0].size();
        for (auto& ligne : matrice) {
            for (size_t k = 0; k < nb; k++) {
                ligne.push_back(nullptr);
            }
        }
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
    if (getCase(i, j) == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (getCase(i-1, j-1) != nullptr) { //Il y a deja une carte a cet endroit (le milieu de la nouvelle carte est occupe)
        return false;
    }
    if (getCase(i-2, j) == nullptr && getCase(i-2, j-2) == nullptr && getCase(i, j-2) == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((getCase(i-2, j) == nullptr || getCase(i-2, j)->getRessource() != RessourceType::NaN) &&
        (getCase(i-2, j-2) == nullptr || getCase(i-2, j-2)->getRessource() != RessourceType::NaN) &&
        (getCase(i, j-2) == nullptr || getCase(i, j-2)->getRessource() != RessourceType::NaN))
        {
            return true;
        }

    return false;
}

bool Plateau::verifInsereHD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    if (getCase(i, j) == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (getCase(i-1, j+1) != nullptr) { //Il y a deja une carte a cet endroit (le milieu de la nouvelle carte est occupe)
        return false;
    }
    if (getCase(i-2, j) == nullptr && getCase(i-2, j+2) == nullptr && getCase(i, j+2) == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((getCase(i-2, j) == nullptr || getCase(i-2, j)->getRessource() != RessourceType::NaN) &&
        (getCase(i-2, j+2) == nullptr || getCase(i-2, j+2)->getRessource() != RessourceType::NaN) &&
        (getCase(i, j+2) == nullptr || getCase(i, j+2)->getRessource() != RessourceType::NaN)) {

        return true;
        }
    return false;
}

bool Plateau::verifInsereBG(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    if (getCase(i, j) == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (getCase(i+1, j-1) != nullptr) { //Il y a deja une carte a cet endroit (le milieu de la nouvelle carte est occupe)
        return false;
    }
    if (getCase(i+2, j) == nullptr && getCase(i+2, j-2) == nullptr && getCase(i, j-2) == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((getCase(i+2, j) == nullptr || getCase(i+2, j)->getRessource() != RessourceType::NaN) &&
        (getCase(i+2, j-2) == nullptr || getCase(i+2, j-2)->getRessource() != RessourceType::NaN) &&
        (getCase(i, j-2) == nullptr || getCase(i, j-2)->getRessource() != RessourceType::NaN)) {
        return true;
        }
    return false;
}

bool Plateau::verifInsereBD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const {
    //IL NE FAUT PAS OUBLIER DE VERIFER SI UN COIN NE RECOUVRE PAS DEJA LE COIN
    if (getCase(i, j) == nullptr) {
        throw PlateauException("ON AJOUTE UNE CARTE DANS UN COIN NULL PTR -> SEGMENTATION FAULT"); //Ajouter une class PlateauException
    }
    if (getCase(i+1, j+1) != nullptr) { //Il y a deja une carte a cet endroit (le milieu de la nouvelle carte est occupe)
        return false;
    }
    if (getCase(i+2, j) == nullptr && getCase(i+2, j+2) == nullptr && getCase(i, j+2) == nullptr) { //Verif importante pour eviter les segmentation fault
        return true;
    }
    if ((getCase(i+2, j) == nullptr || getCase(i+2, j)->getRessource() != RessourceType::NaN) &&
        (getCase(i+2, j+2) == nullptr || getCase(i+2, j+2)->getRessource() != RessourceType::NaN) &&
        (getCase(i, j+2) == nullptr || getCase(i, j+2)->getRessource() != RessourceType::NaN)) {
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
       if (i >= matrice.size() || j >= matrice[i].size()) { //En dehors de la matrice : il n'y a pas de coin ici
        return false;
    }

    if (f == Face::Recto && dynamic_cast<const Codex::CarteDorure*>(&cd) != nullptr ) { //Le cout ne compte que sur le recto
        const Codex::CarteDorure* carte_dorure = dynamic_cast<const Codex::CarteDorure*>(&cd);
        if (!(carte_dorure->verifierRessourcesDispo(ressourceDisponible))) { //Si on ne verifie pas les conditions de la carteDorure
            return false;
        }
        //Si on a une CarteDorure on doit verifier la condition de la CarteDorure
    }
    const Codex::Coin* c = matrice[i][j];
    if (c != nullptr) {
        const RessourceType r = c->getRessource();
        if (r != RessourceType::NaN) { //Coin visible (vide ou avec une ressource/objet) : on peut le recouvrir. NaN = coin cache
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
    //Milieu de la carte : on compte ses ressources (jusqu'a 3) puis on le pose au centre
    for (const auto& m : c.getMilieux(f)) {
        mettreAjourRessourceDispo(m.getRessource(), i-1, j-1);
    }
    matrice[i-1][j-1] = &(c.getCoin(Position::M, f));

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
    //Milieu de la carte : on compte ses ressources (jusqu'a 3) puis on le pose au centre
    for (const auto& m : c.getMilieux(f)) {
        mettreAjourRessourceDispo(m.getRessource(), i-1, j+1);
    }
    matrice[i-1][j+1] = &(c.getCoin(Position::M, f));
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

    //Milieu de la carte : on compte ses ressources (jusqu'a 3) puis on le pose au centre
    for (const auto& m : c.getMilieux(f)) {
        mettreAjourRessourceDispo(m.getRessource(), i+1, j-1);
    }
    matrice[i+1][j-1] = &(c.getCoin(Position::M, f));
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

    //Milieu de la carte : on compte ses ressources (jusqu'a 3) puis on le pose au centre
    for (const auto& m : c.getMilieux(f)) {
        mettreAjourRessourceDispo(m.getRessource(), i+1, j+1);
    }
    matrice[i+1][j+1] = &(c.getCoin(Position::M, f));
}


void Plateau::ajouterCarte(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j) {
    if (peutAjouterCarte(c, f, i, j)) {
        const Codex::Coin* coin = matrice[i][j];
        //On agrandit la matrice AVANT d'inserer : si on ajoute des lignes en haut ou des colonnes a gauche,
        //les coordonnees se decalent, donc on travaille avec une copie de i et j
        size_t ligne = i;
        size_t colonne = j;
        agrandir(ligne, colonne);
        //Nombre de coins deja poses que la nouvelle carte recouvre (pour les Dorures "2 points par coin recouvert").
        //La carte occupe un carre de 3x3 cases et ses 4 coins sont aux 4 coins de ce carre : on cherche son coin haut-gauche
        size_t i0 = ligne, j0 = colonne;
        if (dynamic_cast<const Codex::CoinHG*>(coin)) { i0 = ligne - 2; j0 = colonne - 2; }
        if (dynamic_cast<const Codex::CoinHD*>(coin)) { i0 = ligne - 2; }
        if (dynamic_cast<const Codex::CoinBG*>(coin)) { j0 = colonne - 2; }
        nbCoinsRecouvertsLastMove = 0;
        for (size_t a = i0; a <= i0 + 2; a += 2) {
            for (size_t b = j0; b <= j0 + 2; b += 2) {
                if (matrice[a][b] != nullptr)
                    nbCoinsRecouvertsLastMove++;
            }
        }

        if (dynamic_cast<const Codex::CoinHG*>(coin)) {
            insererHG(c, f, ligne, colonne);
        }
        if (dynamic_cast<const Codex::CoinHD*>(coin)) {
            insererHD(c, f, ligne, colonne);
        }
        if (dynamic_cast<const Codex::CoinBG*>(coin)) {
            insererBG(c, f, ligne, colonne);
        }
        if (dynamic_cast<const Codex::CoinBD*>(coin)) {
            insererBD(c, f, ligne, colonne);
        }
    }
}
vector<pair<size_t, size_t>> Plateau::emplacementsDisponibles(const Codex::CartePlacement& c, Face f) const {
    vector<pair<size_t, size_t>> emplacements;
    for (size_t i = 0; i < matrice.size(); i++) {
        for (size_t j = 0; j < matrice[i].size(); j++) {
            if (peutAjouterCarte(c, f, i, j)) {
                emplacements.push_back({i, j});
            }
        }
    }
    return emplacements;
}
void Plateau::afficher(std::ostream& f) const {
    //Numeros de colonne (chaque case fait 5 caracteres de large)
    f << "    ";
    for (size_t j = 0; j < matrice[0].size(); j++) {
        f << std::setw(3) << j << "  ";
    }
    f << '\n';
    for (size_t i = 0; i < matrice.size(); i++) {
        f << std::setw(3) << i << " "; //Numero de ligne
        for (auto& c : matrice[i]) {
            if (c != nullptr) { c->print(f);}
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


// Ajout
size_t Plateau::getQuantiteRessource(RessourceType targetRessource) const {
    return ressourceDisponible[getIndiceRessource(targetRessource)];
}
