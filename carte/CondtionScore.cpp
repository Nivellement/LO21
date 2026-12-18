//
// Created by Victor Pottier on 13/12/2026.
//

#include "ConditionScore.h"
#include "Ressource.h"

using namespace Codex;

std::size_t ConditionScoreRessource::calculerPoints(const Plateau& plateau) const  {

    // Les points qu'on obtient dépend de la ressource qu'on a de moins
    // Ex : Objectif : 3 points par triplets (Plume, Manuscrit, Encrier)
    // -> Si j'ai 2 manuscrits, 3 encriers, et 3 plumes alors je gagnerai 3 points par manuscrit (ressource la moins fréquente)
    // On doit également prendre en compte les ressources qui apparaissent plusieurs fois en effectuant une division
    vector<size_t> occurencesRequises = transformeListeOccurences(ressources);

    // Le jeu est limité : il est impossible de posséder + d'1 million de ressources
    // Facilite la recherche du minimum
    size_t quantite_min_dispo = 100000000;

    for (size_t i = 0; i < occurencesRequises.size(); i++) {
        if (occurencesRequises.at(i) != 0) {
            size_t quantite_dispo = plateau.getRessourcesDispo().at(i) / occurencesRequises.at(i);

            if (quantite_dispo < quantite_min_dispo) {
                quantite_min_dispo = quantite_dispo;
            }

        }
    }

    return coeff_points * quantite_min_dispo;
}



std::size_t ConditionScoreRecouvrement::calculerPoints(const Plateau& plateau) const {
    return  coeff_points * plateau.getNbCoinsRecouverts();
}