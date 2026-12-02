//
// Created by hans on 17/11/2026.
//

#ifndef CODEX_NATURALIS_PLATEAU_H
#define CODEX_NATURALIS_PLATEAU_H
#include "carte/Carte.h"


class Plateau {
     Codex::Coin* matrice[100][100];

    public :
    explicit Plateau() : matrice{} {}; //Normalement matrice{} met tout a nullptr
    explicit Plateau(Codex::CarteDepart& cd, Face f);
    bool peutAjouterCarte(Codex::CartePlacement& cd, Face f, const size_t& i, const size_t& j) const;
    bool verifInsereHG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereHD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereBG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereBD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    void insererHG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererHD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);

    void ajouterCarte(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);

    void afficher(std::ostream& f) const ;

};


#endif //CODEX_NATURALIS_PLATEAU_H
