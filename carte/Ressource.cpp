#include "Ressource.h"

char symbole(const RessourceType& ressource) {
    switch (ressource) {
        case RessourceType::Ch : return 'C';
        case RessourceType::Pap : return 'P';
        case RessourceType::Loup : return 'L';
        case RessourceType::Vide : return ' ';
        default: return 'X';
    }
}
