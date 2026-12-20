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

bool ConditionScoreMotif::motifPresent(const vector<vector<const Coin*>>& mat, size_t i, size_t j, vector<vector<bool>>& utilisee) const {
    // 1ere carte du motif : un centre de carte (Milieu) de la bonne couleur, pas encore utilise
    const Milieu* centre = dynamic_cast<const Milieu*>(mat[i][j]);
    if (centre == nullptr || centre->getCouleur() != couleurs[0] || utilisee[i][j])
        return false;

    // Les autres cartes : on verifie qu'on reste dans la matrice (les decalages peuvent etre negatifs)
    for (size_t k = 0; k < indicesMotif.size(); k++) {
        const int li = static_cast<int>(i) + indicesMotif[k][0];
        const int co = static_cast<int>(j) + indicesMotif[k][1];
        if (li < 0 || co < 0 || li >= static_cast<int>(mat.size()) || co >= static_cast<int>(mat[li].size()))
            return false;
        const Milieu* autre = dynamic_cast<const Milieu*>(mat[li][co]);
        if (autre == nullptr || autre->getCouleur() != couleurs[k + 1] || utilisee[li][co])
            return false;
    }

    // Le motif est la : ses cartes ne pourront plus servir pour cet objectif
    utilisee[i][j] = true;
    for (size_t k = 0; k < indicesMotif.size(); k++)
        utilisee[i + indicesMotif[k][0]][j + indicesMotif[k][1]] = true;
    return true;
}

std::size_t ConditionScoreMotif::calculerPoints(const Plateau& plateau) const {
    const vector<vector<const Coin*>> mat = plateau.getMatrice();
    vector<vector<bool>> utilisee(mat.size(), vector<bool>(mat.empty() ? 0 : mat[0].size(), false));

    size_t nbMotifs = 0;
    for (size_t i = 0; i < mat.size(); i++)
        for (size_t j = 0; j < mat[i].size(); j++)
            if (motifPresent(mat, i, j, utilisee))
                nbMotifs++;

    return coeff_points * nbMotifs; // coeff_points par motif complet
}
