//
// Created by hans on 17/11/2026.
//

#ifndef CODEX_NATURALIS_PLATEAU_H
#define CODEX_NATURALIS_PLATEAU_H
#include "carte/Carte.h"
#include "Ressource.h"


class Plateau {
     vector<vector<Codex::Coin*>> matrice;
    vector<size_t> ressourcesDispo;
    size_t nbCoinsRecouvertsLastMove;

    public :
    explicit Plateau() : ressourcesDispo{0, 0, 0, 0, 0, 0, 0}, nbCoinsRecouvertsLastMove(0) {}; //Normalement matrice{} met tout a nullptr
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

    vector<size_t> getRessourcesDispo() const {return ressourcesDispo;}
    size_t getQuantiteRessource(RessourceType targetRessource) const;

    size_t getNbCoinsRecouverts() const {return nbCoinsRecouvertsLastMove;}

};


#endif //CODEX_NATURALIS_PLATEAU_H
