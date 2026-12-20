#if !defined(CARTE_H)
#define CARTE_H

#include <vector>
#include <string>
#include <iostream>
#include "Coin.h"
#include "ConditionScore.h"


using namespace std;

/*
 * Carte : classe abstraite, racine de la hiérarchie du diagramme UML.
 * (Les sous-classes - CarteDePlacement, CarteObjectif... - ne sont pas encore écrites.)
 *
 * Carte ne contient que ce qui est commun à toutes les cartes : l'identifiant.
 * Tout ce qui est propre à un type de carte (coins, points, conditions...)
 * sera dans les sous-classes.
 *
 * Recto / verso : le côté posé n'est pas dans la carte, il est mémorisé par
 * CartePlacee (attribut recto) au moment où le joueur pose la carte.
 *
 * Les cartes sont créées et détruites par Jeu ; les autres classes (Pioche,
 * Joueur, Plateau...) n'utilisent que des pointeurs const vers ces cartes.
 * Chaque carte est unique : on interdit donc de la dupliquer.
 */

/*
 * Autre remarque : pour les coins verso je ne peux pas les mettre const en parametre de constructeur car je leur applique setCouleur(c)
 * qui est une methode non-const
 */

enum class Face {Recto, Verso}; //A discuter mais permet de savoir dans Plateau si la carte place est sur sa face recto ou verso
enum class Position {HG, HD, M, BG, BD};//Pour donner la position d'un coin sur une carte

namespace Codex {

    class CarteException {
        string info;

        public:
        explicit CarteException(const string& i) : info(i){}
        const string& getInfo() const { return info;}
    };

    class Carte {
    protected:
        int id;   // identifiant de la carte (unique dans le jeu)

    public:
        explicit Carte(int i) : id(i) {};//Pour éviter des conversions automatique qui n'arrange pas

        virtual ~Carte();// Destructeur virtuel

        // Interdiction de duplication (construction par recopie et affectation)
        Carte(const Carte&) = delete;
        Carte& operator=(const Carte&) = delete;

        // Accesseur en lecture
        int getId() const { return id;}

        // Méthode virtuelle : chaque type de carte sait s'afficher
        virtual void afficherVerso(std::ostream& f) const = 0;
        virtual void afficherRecto(std::ostream& f) const = 0;
        // Deux cartes sont égales si elles ont le même identifiant, tenez en compte dans la défintion de ces méthodes
        bool operator==(const Carte& c) const { return id==c.getId(); }
        bool operator!=(const Carte& c) const { return id!= c.getId(); }
    };

    // Affichage d'une carte de n'importe quel type sur un flux (appelle afficher)
    /*
    On cree deux vecteur qui vont contenir les 4 coins de chaque face (recto et verso)
    On devrait utiliser array au lieu de vector car array nous permet de preciser une taille (=> array<Coin, 4>)
    A reflechir si on attribuit pas une position a chaque coin ou on se met d'accord sur l'ordre.
    Pour le moment je me base sur l'ordre suivant :
    - vector[1] = coin haut gauche,  vector[2] = coin haut droit
    - vector[3] = coin bas gauche, vector[3] = coin bas droit
    Je vais pour le moment considerer les milieux comme des coins car la classe Coin repond parfaitement aux demandes (peut etre une ressource ou un objet)

    */

    class CartePlacement : public Carte {
// Ressource au centre du verso d'une carte Ressource ou Dorure : celle de sa couleur
RessourceType ressourceCentre(Couleur c);
    protected :
        Couleur couleur;
        vector<Coin*> verso;
        vector<Coin*> recto;
        vector<Milieu> milieuVerso; //On va utiliser un vecteur pour le milieu car il est possible d'avoir jusqu'a 3 ressources/objets au mileiu d'une carte
        vector<Milieu> milieuRecto;
        size_t pointsCarte = 0;


    public :
        CartePlacement( int i, const Couleur& c, RessourceType vhg, RessourceType vhd, RessourceType vbg, RessourceType vbd
        , RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd, const vector<RessourceType>& vm, const vector<RessourceType>& rm, size_t pts = 0); // v = verso, r = recto
// Les 8 coins sont crees avec new dans le constructeur : on les detruit ici
~CartePlacement();
// Pas de copie : deux cartes partageraient les memes coins
CartePlacement(const CartePlacement&) = delete;
CartePlacement& operator=(const CartePlacement&) = delete;
        Couleur getCouleur() const {return couleur;}
        const Coin& getCoin(Position p, Face f) const; //Permet de renvoyer n'importe quel coin (meme les coins du milieu)
        Milieu& getMilieu(size_t i, Face f);
        //Tous les milieux d'une face (au moins 1, eventuellement vide) : sert a compter les ressources du centre
        const vector<Milieu>& getMilieux(Face f) const { return (f == Face::Verso) ? milieuVerso : milieuRecto; }
        void afficherVerso(std::ostream& f) const override;
        void afficherRecto(std::ostream &f) const override;
        const size_t& getPoints() const {return pointsCarte;}

    };

ostream& operator<<(ostream& f, const CartePlacement& cp);

    //CarteDepart prend exactement les meme attributs qu'une carte de placement aucune difference
    class CarteDepart : public CartePlacement {

    public :
        CarteDepart( int i, const Couleur& c, RessourceType vhg, RessourceType vhd, RessourceType vbg, RessourceType vbd
        , RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd, const vector<RessourceType>& vm, const vector<RessourceType>& rm, size_t pts = 0) : CartePlacement(i, c, vhg, vhd, vbg, vbd, rhg, rhd, rbg, rbd, vm, rm, pts){}

    };

    ostream& operator<<(ostream& f, const CarteDepart& cd);


    class CarteRessource : public CartePlacement {
    public :
        CarteRessource(int i, const Couleur& c, RessourceType vhg, RessourceType vhd, RessourceType vbg, RessourceType vbd
        , RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd, const vector<RessourceType>& vm, const vector<RessourceType>& rm, size_t pts = 0) : CartePlacement(i, c, vhg, vhd, vbg, vbd, rhg, rhd, rbg, rbd, vm, rm, pts){}

        CarteRessource( int i, const Couleur& c, RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd,
        size_t pts = 0);
    };

    ostream& operator<<(ostream& f, const CarteRessource& cp);


    class CarteDorure : public CartePlacement {
    private:
        // Les conditions de score sont polymorphiques
        const ConditionScore& condition;
        const vector<RessourceType> ressourcesRequises;
    public :
        CarteDorure(int i, const Couleur& c, RessourceType rhg, RessourceType rhd, RessourceType rbg, RessourceType rbd, const ConditionScore& cs, const vector<RessourceType>& res, size_t pts = 0) : CartePlacement(i, c, RessourceType::Vide, RessourceType::Vide,RessourceType::Vide, RessourceType::Vide ,rhg, rhd, rbg, rbd, {ressourceCentre(c)}, {}, pts), condition(cs), ressourcesRequises(res){}
        bool verifierRessourcesDispo(const vector<size_t>& resDispo) const;
        void afficherRecto(std::ostream &f) const override;
        void afficherVerso(std::ostream &f) const override;
        size_t getPointsCarte(const Plateau& p) const {return condition.calculerPoints(p);}
const ConditionScore& getCondition() const {return condition;}
const vector<RessourceType>& getRessourcesRequises() const {return ressourcesRequises;}
    };

    ostream& operator<<(ostream& f, const CarteDorure& cp);

}

#endif
