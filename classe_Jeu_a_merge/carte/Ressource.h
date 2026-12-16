#if !defined(RESSOURCE_H)
#define RESSOURCE_H

#include <iostream>

// Représentation simplifiée des ressources (Vide et NaN sont juste des indicateurs utiles pour connaitre le contenu d'un coin
// Vide : Coin disponible mais ne contenant aucune ressource
// NaN : Coin totalement indisponible
enum class RessourceType {Ch, Pap, Loup, Feuille, Encrier, Manuscrit, Plume, Vide, NaN};

// Obtenir l'indice d'une ressource dans la liste d'occurrences
size_t getIndiceRessource(RessourceType res);

// Renvoyer une liste d'occurrences à partir d'une liste de ressources
std::vector<size_t> transformeListeOccurences(const std::vector<RessourceType>& res);

#endif
