#include "Ressource.h"

char symbole(const RessourceType& ressource) {
    switch (ressource) {
        case RessourceType::Ch : return 'C';
        case RessourceType::Insecte : return 'I';
        case RessourceType::Feuille : return 'F';
        case RessourceType::Loup : return 'L';
        case RessourceType::Encrier : return 'E';
        case RessourceType::Manuscrit : return 'M';
        case RessourceType::Plume : return 'P';
        case RessourceType::Vide : return ' ';
        default: return 'X';
    }
}

// Obtenir l'indice d'une ressource dans la liste d'occurrences
size_t getIndiceRessource(const RessourceType res) {
    // Meme ordre que Plateau::ressourceDisponible
    switch (res) {
        case RessourceType::Ch:        return 0;
        case RessourceType::Insecte:   return 1;
        case RessourceType::Loup:      return 2;
        case RessourceType::Feuille:   return 3;
        case RessourceType::Manuscrit: return 4;
        case RessourceType::Encrier:   return 5;
        case RessourceType::Plume:     return 6;
        default:                       return 7; // Vide ou NaN : pas une ressource
    }
}
// Renvoyer une liste d'occurrences à partir d'une liste de ressources
std::vector<size_t> transformeListeOccurences(const std::vector<RessourceType>& res) {
    std::vector<size_t> liste_occurences = {0, 0, 0, 0, 0, 0, 0};

    for (auto it = res.begin(); it != res.end(); it++) {
        liste_occurences.at(getIndiceRessource(*it))++;
    }

    return liste_occurences;
}
