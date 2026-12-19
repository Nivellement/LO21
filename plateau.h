//
// Created by hans on 17/11/2026.
//

#ifndef CODEX_NATURALIS_PLATEAU_H
#define CODEX_NATURALIS_PLATEAU_H
#include <string>
#include <utility>
#include <vector>

enum class Face;
enum class RessourceType;

namespace Codex {
    class CartePlacement;
    class CarteDepart;
    class Coin;
}

using namespace std;


using namespace std;


class PlateauException {
    string info;

public:
    explicit PlateauException(const string& i) : info(i){}
    const string& getInfo() const { return info;}
};

class Plateau {
    //Matrice dynamique : elle commence en 3x3 (la carte de depart) et grandit quand on pose des cartes sur les bords.
    //On garde des pointeurs : Coin est abstraite et on a besoin du vrai type (CoinHG, CoinHD...) pour les dynamic_cast
    vector<std::vector<const Codex::Coin*>> matrice;

    size_t nbCoinsRecouvertsLastMove;


    vector<size_t> ressourceDisponible; //Indice allant de 0 a 6
    /* Index
     * 0  : Champignon
     * 1  : Insecte
     * 2  : Loup
     * 3  : Feuille
     * 4  : Manuscrit
     * 5  : Encrier
     * 6  : Plume
     */
    //Renvoie la case (i, j), ou nullptr si (i, j) est en dehors de la matrice
    const Codex::Coin* getCase(size_t i, size_t j) const;
    //Ajoute des lignes / colonnes vides pour qu'il y ait 2 cases autour de (i, j), et decale i et j si besoin
    void agrandir(size_t& i, size_t& j);

    public :
    //explicit Plateau() : matrice{}, ressourceDisponible{} {}; //Normalement matrice{} met tout a nullptr et ressourceDisponible{} tout a Zeros
    explicit Plateau(const Codex::CarteDepart& cd, Face f);
    void mettreAjourRessourceDispo(const RessourceType& rAjout, size_t i,  size_t j);
    bool peutAjouterCarte(const Codex::CartePlacement& cd, Face f, const size_t& i, const size_t& j) const;
    bool verifInsereHG(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereHD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereBG(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    bool verifInsereBD(const Codex::CartePlacement& cAjouter, const Face& f, const size_t& i, const size_t& j) const;
    void insererHG(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererHD(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBG(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    void insererBD(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    bool verifConditionRessource(const vector<RessourceType>& r) const;
    void ajouterCarte(const Codex::CartePlacement& c, Face f, const size_t& i, const size_t& j);
    size_t getNbLignes() const { return matrice.size(); }
    size_t getNbColonnes() const { return matrice[0].size(); }
    //Toutes les positions (i, j) ou la carte c peut etre posee sur la face f
    vector<pair<size_t, size_t>> emplacementsDisponibles(const Codex::CartePlacement& c, Face f) const;
    void afficher(std::ostream& f) const ;
    void afficherRessources(std::ostream& os) const;

    vector<size_t> getRessourcesDispo() const {return ressourceDisponible;}
    size_t getQuantiteRessource(RessourceType targetRessource) const;

    size_t getNbCoinsRecouverts() const {return nbCoinsRecouvertsLastMove;}
    vector<std::vector<const Codex::Coin*>> getMatrice() const {return matrice;}
};


#endif //CODEX_NATURALIS_PLATEAU_H
