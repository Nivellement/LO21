//
// Created by hans on 17/11/2026.
//

#ifndef CODEX_NATURALIS_PLATEAU_H
#define CODEX_NATURALIS_PLATEAU_H
#include "carte/Carte.h"

class PlateauException {
    string info;

public:
    explicit PlateauException(const string& i) : info(i){}
    const string& getInfo() const { return info;}
};

class Plateau {
    const Codex::Coin* matrice[100][100];
    size_t ressourceDisponible[7]; //Indice allant de 0 a 6
    /* Index
     * 0  : Champignon
     * 1  : Insecte
     * 2  : Loup
     * 3  : Feuille
     * 4  : Manuscrit
     * 5  : Encrier
     * 6  : Plume
     */

    public :
    //explicit Plateau() : matrice{}, ressourceDisponible{} {}; //Normalement matrice{} met tout a nullptr et ressourceDisponible{} tout a Zeros
    explicit Plateau(const Codex::CarteDepart& cd, Face f);
    void mettreAjourRessourceDispo(const RessourceType& rAjout, size_t i,  size_t j);
    bool peutAjouterCarte(Codex::CartePlacement& cd, Face f, const size_t& i, const size_t& j);
    bool verifInsereHG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j);
    bool verifInsereHD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j);
    bool verifInsereBG(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j);
    bool verifInsereBD(Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j);
    void insererHG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererHD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBG(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBD(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    bool verifConditionRessource(const vector<RessourceType>& r) const;
    void ajouterCarte(Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);

    void afficher(std::ostream& f) const ;

};


#endif //CODEX_NATURALIS_PLATEAU_H
