#ifndef IA_H_INCLUDED
#define IA_H_INCLUDED

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "carte/Coin.h"

namespace Codex {

    class TyborException {
        std::string info;
    public:
        explicit TyborException(const std::string& i) : info(i) {}
        const std::string& getInfo() const { return info; }
    };

    enum class Difficulte { Facile, Normal, Difficile };

    // Les actions possibles pour une colonne
    enum class MouvementTybor { ValiderDorure, PrendreDorure, PrendreRessource, Aucun };

    struct TourTybor {
        MouvementTybor gauche;
        MouvementTybor droite;
    };

    bool couleurValide(Couleur c);
    bool ressourceValide(RessourceType r);
    RessourceType ressourceDeCouleur(Couleur c);

    // Informations des deux cartes visibles d'une colonne.
    // ManagerSolo remplira ces informations a partir des vraies cartes.
    class ColonneTybor {
    private:
        bool dorurePresente;
        Couleur couleurDorure;
        std::size_t pointsDorure;
        std::vector<RessourceType> coutDorure;
        bool dorureObjectif;
        Couleur couleurRessource;

    public:
        explicit ColonneTybor(Couleur ressource); // pas de Dorure dans la colonne
        ColonneTybor(Couleur couleurD, std::size_t points,
                     const std::vector<RessourceType>& ressourcesExigees,
                     bool correspondObjectif, Couleur ressource);

        bool aDorure() const { return dorurePresente; }
        bool aRessource() const { return couleurRessource != Couleur::NaN; }
        Couleur getCouleurDorure() const { return couleurDorure; }
        std::size_t getPointsDorure() const { return pointsDorure; }
        const std::vector<RessourceType>& getCoutDorure() const { return coutDorure; }
        bool dorureCorrespondObjectif() const { return dorureObjectif; }
        Couleur getCouleurRessource() const { return couleurRessource; }
    };

    // Classe mere pour l'adversaire du mode solo
    class IA {
    public:
        virtual ~IA() = default;
        virtual void initialiser(const std::vector<Couleur>& couleursDepart) = 0;
        virtual std::size_t getNbCartesDepart() const = 0; // nombre de cartes Ressource a donner au depart
        virtual TourTybor jouerTour(const ColonneTybor& gauche, const ColonneTybor& droite) = 0;
        virtual std::size_t getScore() const = 0;
        virtual void afficher(std::ostream& f) const = 0;
        // Sauvegarde : l'IA ecrit puis relit elle-meme son etat (une ligne de texte)
        virtual void sauvegarder(std::ostream& f) const = 0;
        virtual void charger(std::istream& f) = 0;
    };

    std::ostream& operator<<(std::ostream& f, const IA& ia);
}

#endif
