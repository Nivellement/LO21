#include "Carte.h"
namespace Codex {
    Carte::~Carte() = default;
}
using namespace Codex;


//***Carte***///

std::ostream& operator<<(std::ostream& f, const Carte& c) {
    f <<"Id = " << c.getId() << endl;
    return f;
}

//***Carte***///

//***CartePlacement***///
CartePlacement::CartePlacement(const int i, const string& c, CoinHG& vhg, CoinHD& vhd, CoinBG& vbg, CoinBD& vbd
        , CoinHG& rhg, CoinHD& rhd, CoinBG& rbg, CoinBD& rbd, vector<Milieu>& vm, vector<Milieu>& rm) : Carte(i) {

}    //L'attribut position des coins est instancie dans le constructeur de CartePlacement => CartePlace plus tres utile !?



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
            return verso[0];
        }
        else if (p == Position::HD) {
            return verso[1];
        }
        else if (p == Position::BG) {
            return verso[2];
        }
        else if (p == Position::BD) {
            return verso[3];
        }
    }
    else {
        if (p == Position::HG) {
            return recto[0];
        }
        else if (p == Position::HD) {
            return recto[1];
        }
        else if (p == Position::BG) {
            return recto[2];
        }
        else if (p == Position::BD) {
            return recto[3];
        }

    }
    throw CarteException("IL FAUT UTILISER GETMILIEU POUR LES MILIEU ET PAS GETCOIN!!!!"); //SIMPLE ERROR DE VERIF DE CODE
}

Milieu& CartePlacement::getMilieuVerso(const size_t i, Face f) {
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

//***CartePlacement***///
