#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "carte/Carte.h"
#include "carte/CarteObjectif.h"
#include "plateau.h"

namespace Codex {

class JoueurException {
    std::string info;
public:
    explicit JoueurException(const std::string& message) : info(message) {}
    const std::string& getInfo() const { return info; }
};

class Joueur {
private:
    std::string nom;
    std::size_t score;
    std::vector<const CartePlacement*> mainCartes;
    const ::CarteObjectif* objectifSecret;

    // Carte de depart et face choisie (pour l'affichage, et en attendant que le plateau soit initialise avec)
    const CarteDepart* carteDepart;
    Face faceDepart;

    // Plateau est dans l'espace de noms global pour le moment.
    // ATTENTION : il reste vide tant que son constructeur n'accepte pas la carte const.
    ::Plateau plateau;

    static const std::size_t TAILLE_MAIN = 3;

public:
    Joueur(const std::string& nom, const CarteDepart& depart, Face face);
    ~Joueur() = default;

    Joueur(const Joueur&) = delete;
    Joueur& operator=(const Joueur&) = delete;

    const std::string& getNom() const { return nom; }
    std::size_t getScore() const { return score; }
    void ajouterPoints(std::size_t points) { score += points; }

    std::size_t getNbCartesMain() const { return mainCartes.size(); }
    const CartePlacement& getCarteMain(std::size_t indice) const;
    void ajouterCarteMain(const CartePlacement& carte);
    void retirerCarteMain(std::size_t indice);

    void setObjectifSecret(const ::CarteObjectif& objectif) { objectifSecret = &objectif; }
    const ::CarteObjectif& getObjectifSecret() const;

    // Les ressources sont gerees par Plateau : on passe par getPlateau() quand on en a besoin
    // (version const pour verifier un coup, non const pour poser une carte)
    const ::Plateau& getPlateau() const { return plateau; }
    ::Plateau& getPlateau() { return plateau; }

    const CarteDepart& getCarteDepart() const { return *carteDepart; }
    Face getFaceDepart() const { return faceDepart; }

    void afficher(std::ostream& f) const;
};

std::ostream& operator<<(std::ostream& f, const Joueur& j);

} // namespace Codex

#endif // PLAYER_H_INCLUDED
