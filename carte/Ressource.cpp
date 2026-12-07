#include "Ressource.h"

char symbole(const RessourceType& ressource) {
    switch (ressource) {
        case RessourceType::Ch : return 'C';
        case RessourceType::Insecte : return 'I';
        case RessourceType::Feuille : return 'F';
        case RessourceType::Loup : return 'L';
        case RessourceType::Encrier : return 'E';
        case RessourceType::Manuscrit : return 'M';
        case RessourceType::Vide : return ' ';
        default: return 'X';
    }
}
