#include "Carte.h"
namespace Codex {
    Carte::~Carte() = default;
}
using namespace Codex;


//***Carte***///

//***Carte***///

//***CartePlacement***///
CartePlacement::CartePlacement(int i, const Couleur& c, RessourceType vhg, RessourceType vhd, RessourceType vbg, RessourceType vbd
        , RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd, const vector<RessourceType>& vm, const vector<RessourceType>& rm, size_t pts) : Carte(i),
    couleur(c),verso {new CoinHG(vhg), new CoinHD(vhd), new CoinBG(vbg), new CoinBD(vbd)}, recto{new CoinHG(rhg), new CoinHD(rhd), new CoinBG(rbg), new CoinBD(rbd)}, pointsCarte(pts)  {

        for (auto& m : vm) {
            milieuVerso.push_back(Milieu(m));
        }
        for (auto& m : rm) {
            milieuRecto.push_back(Milieu(m));
        }
verso[0]->setCouleur(c); verso[1]->setCouleur(c); verso[2]->setCouleur(c); verso[3]->setCouleur(c);
recto[0]->setCouleur(c); recto[1]->setCouleur(c); recto[2]->setCouleur(c); recto[3]->setCouleur(c);
    //Une face sans rien au centre a quand meme un milieu (vide) : comme ca getCoin(Position::M, f) marche toujours
    //et le Plateau peut marquer le centre de chaque carte posee
    if (milieuVerso.empty()) {
        milieuVerso.push_back(Milieu());
    }
    if (milieuRecto.empty()) {
        milieuRecto.push_back(Milieu());
    }

    for (auto& m : milieuVerso) {
        m.setCouleur(c);
    }

    for (auto& m : milieuRecto) {
        m.setCouleur(c);
    }
}

CartePlacement::~CartePlacement() {
    for (Coin* c : verso) delete c;
    for (Coin* c : recto) delete c;
}

RessourceType Codex::ressourceCentre(Couleur c) {
    switch (c) {
        case Couleur::Rouge:  return RessourceType::Ch;
        case Couleur::Vert:   return RessourceType::Feuille;
        case Couleur::Bleu:   return RessourceType::Loup;
        case Couleur::Violet: return RessourceType::Insecte;
        default:              return RessourceType::Vide;
    }
}

ostream& Codex::operator<<(ostream& f, const CartePlacement& cp){

    f << "Recto : \n"; cp.afficherRecto(f);
    f << "\n" <<"Verso : \n"; cp.afficherVerso(f);

    return f;
}

const Coin& CartePlacement::getCoin(const Position p, const Face f) const {

    if (f == Face::Verso) {
        if (p == Position::HG) {
            return *verso[0];
        }
        else if (p == Position::HD) {
            return *verso[1];
        }
        else if (p == Position::BG) {
            return *verso[2];
        }
        else if (p == Position::BD) {
            return *verso[3];
        }
        else if (p == Position::M) {
            return milieuVerso[0];
        }
    }
    else {
        if (p == Position::HG) {
            return *recto[0];
        }
        else if (p == Position::HD) {
            return *recto[1];
        }
        else if (p == Position::BG) {
            return *recto[2];
        }
        else if (p == Position::BD) {
            return *recto[3];
        }
        else if (p == Position::M) {
            return milieuRecto[0];
        }

    }
    throw CarteException("IL FAUT UTILISER GETMILIEU POUR LES MILIEU ET PAS GETCOIN!!!!"); //SIMPLE ERROR DE VERIF DE CODE
}

Milieu& CartePlacement::getMilieu(const size_t i, const Face f) {
    vector<Milieu>& milieux = (f == Face::Verso) ? milieuVerso : milieuRecto;
    if (i < milieux.size()) { //On verifie que ce milieu existe vraiment (une face peut en avoir 1, 2 ou 3)
        return milieux[i];
    }
    throw CarteException("Pas de milieu a cet indice sur cette face (au maximum 3 trucs au centre d'une carte)");
}

void CartePlacement::afficherRecto(std::ostream& f) const {
    recto[0]->print(f);
    recto[1]->print(f);
    f << "\n";
    size_t i = 0;
    for (auto& m : milieuRecto) {
        f << "|"; m.print(f); f << "  |";
        f << "\n";
        i++; //J'aimerais que toutes les cartes ont la me dimension d'affichage malgre le fait que leur vecteur milieu n'est pas de la meme taille
    }
    if (pointsCarte > 0) { // carte Ressource qui rapporte des points
        f << "| " << "\033[33m" << pointsCarte << (pointsCarte > 1 ? " pts " : " pt  ") << "\033[0m" << " |\n";
        i++;
    }
    while (i<4) {
        f << "|        |\n";
        i++;
    }
    recto[2]->print(f);
    recto[3]->print(f);
}

void CartePlacement::afficherVerso(std::ostream& f) const {
    verso[0]->print(f);
    verso[1]->print(f);
    f << "\n";
    size_t i = 0;
    for (auto& m : milieuVerso) {
        f << "|"; m.print(f); f << "  |";
        f << "\n";
        i++; //J'aimerais que toutes les cartes ont la me dimension d'affichage malgre le fait que leur vecteur milieu n'est pas de la meme taille
    }
    while (i<4) {
        f << "|        |\n";
        i++;
    }
    verso[2]->print(f);
    verso[3]->print(f);
}


//***CartePlacement***///


// Recto : les coins imprimes ; verso : 4 coins vides et la ressource de la couleur au centre
CarteRessource::CarteRessource(int i, const Couleur& c, RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd,
         size_t pts) : CartePlacement(i, c, RessourceType::Vide, RessourceType::Vide,RessourceType::Vide, RessourceType::Vide, rhg, rhd, rbg, rbd, {ressourceCentre(c)}, {}, pts) {}

void CarteDorure::afficherRecto(std::ostream &f) const {
    recto[0]->print(f);
    recto[1]->print(f);
    f << "\n";
    size_t i = 0;
    for (auto& m : milieuRecto) {
        f << "|"; m.print(f); f << "  |";
        f << "\n";
        i++;
    }
    f << "| " << "\033[33m" << textePoints(condition) << "\033[0m" << " |\n"; // points de la Dorure
    i++;
    while (i<3) {
        f << "|        |\n";
        i++;
    }
    f << "| " << "\033[33m" ;
    size_t n = 0;
    for (auto& ressReq : ressourcesRequises) {
        f << symbole(ressReq);
        n++;
    }
    while (n < 6) { f << " "; n++; } // meme largeur que les autres lignes
    f << "\033[0m" << " |" << "\n";
    recto[2]->print(f);
    recto[3]->print(f);
}
// Points d'une Dorure en 6 caracteres : "3 pts", "1/P" (1 point par plume) ou "2/coin"
static std::string textePoints(const ConditionScore& c) {
    std::string s = std::to_string(c.getCoeffPoints());
    if (const ConditionScoreRessource* r = dynamic_cast<const ConditionScoreRessource*>(&c)) {
        s += "/";
        for (RessourceType x : r->getConditionRessource()) s += symbole(x);
    }
    else if (dynamic_cast<const ConditionScoreRecouvrement*>(&c) != nullptr)
        s += "/coin";
    else
        s += " pts";
    while (s.size() < 6) s += ' ';
    return s;
}

void CarteDorure::afficherVerso(std::ostream &f) const {
    verso[0]->print(f);
    verso[1]->print(f);
    f << "\n";
    size_t i = 0;
    for (auto& m : milieuVerso) {
        f << "|"; m.print(f); f << "  |";
        f << "\n";
        i++; //J'aimerais que toutes les cartes ont la me dimension d'affichage malgre le fait que leur vecteur milieu n'est pas de la meme taille
    }
    while (i<3) {
        f << "|        |\n";
        i++;
    }
f << "|        |\n"; // pas de cout au dos d'une Dorure
    verso[2]->print(f);
    verso[3]->print(f);
}

//REVOIR verifierRessourcesDispo
 bool CarteDorure::verifierRessourcesDispo(const vector<size_t>& resDispo) const {
    vector<size_t> coutCarte = transformeListeOccurences(ressourcesRequises);


    for (size_t i = 0; i < coutCarte.size(); i++) {
        if (coutCarte[i] > resDispo[i]) {
            return false;
        }
    }
    return true;
}




//Affichage cout << pour les cartes :

ostream& Codex::operator<<(ostream& f, const CarteDepart& cd) {
    f << "\nRecto : \n"; cd.afficherRecto(f);
    f << "\n" <<"Verso : \n"; cd.afficherVerso(f);

    return f;
}

ostream& Codex::operator<<(ostream& f, const CarteRessource& cd) {
    f << "\nRecto : \n"; cd.afficherRecto(f);
    f << "\n" <<"Verso : \n"; cd.afficherVerso(f);

    return f;
}

ostream& Codex::operator<<(ostream& f, const CarteDorure& cd) {
    f << "\nRecto : \n"; cd.afficherRecto(f);
    f << "\n" <<"Verso : \n"; cd.afficherVerso(f);

    return f;
}
