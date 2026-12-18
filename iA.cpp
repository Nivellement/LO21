#include "iA.h"

namespace Codex {

    bool couleurValide(Couleur c) {
        return c == Couleur::Rouge || c == Couleur::Vert
            || c == Couleur::Bleu || c == Couleur::Violet;
    }

    bool ressourceValide(RessourceType r) {
        return r == RessourceType::Ch || r == RessourceType::Feuille
            || r == RessourceType::Loup || r == RessourceType::Insecte;
    }

    // Ressource presente au verso de chaque couleur
    RessourceType ressourceDeCouleur(Couleur c) {
        switch (c) {
            case Couleur::Rouge:  return RessourceType::Ch;
            case Couleur::Vert:   return RessourceType::Feuille;
            case Couleur::Bleu:   return RessourceType::Loup;
            case Couleur::Violet: return RessourceType::Insecte;
            default: throw TyborException("Couleur sans ressource");
        }
    }

    ColonneTybor::ColonneTybor(Couleur ressource)
        : dorurePresente(false), couleurDorure(Couleur::NaN), pointsDorure(0),
          coutDorure(), dorureObjectif(false), couleurRessource(ressource)
    {
        if (ressource != Couleur::NaN && !couleurValide(ressource))
            throw TyborException("Couleur de la carte Ressource invalide");
    }

    ColonneTybor::ColonneTybor(Couleur couleurD, std::size_t points,
                               const std::vector<RessourceType>& ressourcesExigees,
                               bool correspondObjectif, Couleur ressource)
        : dorurePresente(true), couleurDorure(couleurD), pointsDorure(points),
          coutDorure(ressourcesExigees), dorureObjectif(correspondObjectif),
          couleurRessource(ressource)
    {
        if (!couleurValide(couleurD))
            throw TyborException("Couleur de la Dorure invalide");
        if (points < 1 || points > 5)
            throw TyborException("Une Dorure rapporte entre 1 et 5 points");
        if (ressourcesExigees.empty())
            throw TyborException("Cout de la Dorure manquant");
        for (RessourceType r : ressourcesExigees) {
            if (!ressourceValide(r))
                throw TyborException("Ressource invalide dans le cout de la Dorure");
        }
        if (ressource != Couleur::NaN && !couleurValide(ressource))
            throw TyborException("Couleur de la carte Ressource invalide");
    }

    std::ostream& operator<<(std::ostream& f, const IA& ia) {
        ia.afficher(f);
        return f;
    }
}
