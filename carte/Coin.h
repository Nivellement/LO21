#if !defined(COIN_H)
#define COIN_H

#include <iostream>
#include "Ressource.h"
#include "Objet.h"

/*
 * Coin : un coin d'une carte.
 *
 * Un coin peut être vide ; sinon il contient UNE ressource ou UN objet
 * (jamais les deux).
 *
 * Le coin ne possède ni la ressource ni l'objet : il garde seulement leur
 * adresse. Les objets Ressource / Objet passés au constructeur doivent donc
 * exister plus longtemps que le coin (pas de temporaire).
 */
//ATTENTION : l'attribut position de coin est instancie a la creation de la carte
//+ Utiliser en parametre a la palce de int position pour renvoyer un coin precis de la partie verso ou recto d'une carte

enum class Couleur {Vert, Rouge, Bleu, Violet, NaN}; //NaN car je crois qu'il y a des cartes sans couleurs

namespace Codex {
    class Coin {
        friend class CartePlacement;

    protected:
        //Les attributs en protected car permet aux classes filles d'acceder par leur nom aux attributs
        RessourceType ressource;   // nullptr si le coin ne contient pas de ressource
        Objet* objet;           // nullptr si le coin ne contient pas d'objet
        Couleur couleur;

        static const char* ansi(Couleur c);      // static : pas besoin de this
        char symbole() const;
        void setCouleur(const Couleur c) { couleur = c; }

    public:
        // Coin vide
        explicit Coin() : ressource(RessourceType::Vide), objet(nullptr), couleur(Couleur::NaN) {}

        // Coin un constructeur pour chaque possibilité de coin faisable. Le bon sera appeler automatiquement.
        explicit Coin(const RessourceType& r) : ressource(r), objet(nullptr), couleur(Couleur::NaN) {}
        explicit Coin(Objet& o) : ressource(RessourceType::NaN), objet(&o), couleur(Couleur::NaN) {}

        virtual ~Coin() = default; //Savoir qui est responsable de la destruction de Objet*

        // Truc qui sera sûrement utile
        bool estVide() const { return (objet == nullptr && ressource == RessourceType::NaN ); }
        bool aRessource() const { return (ressource != RessourceType::NaN); }
        bool aObjet() const {return (objet != nullptr);}

        // Accesseurs **en lecture uniquement**: renvoient nullptr si le coin ne contient pas ce type d'élément
        const RessourceType& getRessource() const {return ressource;}
        const Objet* getObjet() const {return objet;};
        virtual void print(std::ostream& f) const = 0;   // pure => Coin abstraite
    };

    class CoinHG : public Coin {
        bool recouvre; //Cet attribut va nous permettre de realiser les verifications pour savoir si on peut poser une carte

        public:
            CoinHG() : Coin(), recouvre(false) {}
            ~CoinHG() override = default;
            explicit CoinHG(const RessourceType& r) : Coin(r), recouvre(false) {}
            explicit CoinHG(Objet& o) : Coin(o), recouvre(false) {}
            void print(std::ostream& f) const override;
            void setRecouvre(const bool r) { recouvre = r; }

    };

    class CoinBG : public Coin {
        bool recouvre; //Cet attribut va nous permettre de realiser les verifications pour savoir si on peut poser une carte

    public:
        CoinBG() : Coin(), recouvre(false) {}
        ~CoinBG() override = default;
        explicit CoinBG(const RessourceType& r) : Coin(r), recouvre(false) {}
        explicit CoinBG(Objet& o) : Coin(o), recouvre(false) {}
        void print(std::ostream& f) const override;

    };

    class CoinHD : public Coin {
        bool recouvre; //Cet attribut va nous permettre de realiser les verifications pour savoir si on peut poser une carte

    public:
        CoinHD() : Coin(), recouvre(false) {}
        ~CoinHD() override = default;
        explicit CoinHD(const RessourceType& r) : Coin(r), recouvre(false) {}
        explicit CoinHD(Objet& o) : Coin(o), recouvre(false) {}
        void print(std::ostream& f) const override;

    };

    class CoinBD : public Coin {
        bool recouvre; //Cet attribut va nous permettre de realiser les verifications pour savoir si on peut poser une carte

    public:
        CoinBD() : Coin(), recouvre(false) {}
        ~CoinBD() override = default;
        explicit CoinBD(const RessourceType& r) : Coin(r), recouvre(false) {}
        explicit CoinBD(Objet& o) : Coin(o), recouvre(false) {}
        void print(std::ostream& f) const override;

    };

    class Milieu : public Coin {
        public:
        Milieu() : Coin() {}
        ~Milieu() override = default;
        explicit Milieu(const RessourceType& r) : Coin(r) {}
        explicit Milieu(Objet& o) : Coin(o) {}
        void print(std::ostream& f) const override;

    };
}

#endif
