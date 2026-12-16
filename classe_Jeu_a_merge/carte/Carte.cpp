#include "Carte.h"
namespace Codex {
    Carte::~Carte() = default;
}
using namespace Codex;


//***Carte***///

//***Carte***///

//***CartePlacement***///
CartePlacement::CartePlacement(const int i, const Couleur& c, const CoinHG& vhg, const CoinHD& vhd, const CoinBG& vbg, const CoinBD& vbd
        , const CoinHG& rhg, const CoinHD& rhd, const CoinBG& rbg, const CoinBD& rbd, const vector<Milieu>& vm, const vector<Milieu>& rm) : Carte(i),couleur(c),
        verso{&vhg, &vhd, &vbg, &vbd}, recto{&rhg, &rhd, &rbg, &rbd}  {
        vhg.setCouleur(c); vhd.setCouleur(c); vbd.setCouleur(c); vbg.setCouleur(c);

    for (auto& m : vm) {
        m.setCouleur(c);
        verso = {&vhg, &vhd, &vbg, &vbd};
    }

    for (auto& m : rm) {
        m.setCouleur(c);
    }
}



ostream& Codex::operator<<(ostream& f, CartePlacement& cp){

    f <<"Id = " << cp.getId() << endl;
    f <<"Verso : " << endl;
    cp.getCoin(Position::HD, Face::Verso).print(f);
    f <<"\t";
    cp.getCoin(Position::M, Face::Verso).print(f);
    f <<"----------"<<endl;
    cp.getCoin(Position::BG, Face::Verso).print(f);
    f <<"\t";
    cp.getCoin(Position::BG, Face::Verso).print(f);
    f<<endl;
    f <<"Recto : " << endl;
    cp.getCoin(Position::HG, Face::Recto).print(f);
    f <<"\t";
    cp.getCoin(Position::HD, Face::Recto).print(f);
    f <<endl;
    f <<"\t";
    cp.getCoin(Position::M, Face::Recto).print(f);
    f<<"----------"<<endl;
    cp.getCoin(Position::BG, Face::Recto).print(f);
    f<<"\t";
    cp.getCoin(Position::BG, Face::Recto).print(f);
    f<<endl;

    return f;
}

Coin& CartePlacement::getCoin(const Position p, const Face f) {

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
    if (i <= 2) {
        if (f == Face::Verso) {
            return milieuVerso[i];
        }
        else {
            return milieuRecto[i];
        }
    }

    throw CarteException("Il peut y avoir au maximum 3 trucs au centre d'une carte donc i compris entre 0 et 2");
}

bool CarteDorure::verifierRessourcesDispo(const vector<RessourceType>& res) {
    vector<size_t> coutCarte = transformeListeOccurences(ressourcesRequises);
    vector<size_t> resDispo = transformeListeOccurences(res);

    for (size_t i = 0; i < coutCarte.size(); i++) {
        if (coutCarte[i] > resDispo[i]) {
            return false;
        }
    }
    return true;
}


//***CartePlacement***///
