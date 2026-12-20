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

bool ConditionScoreMotif::verifConditionMotif(const Plateau& plateau, const size_t& i, const size_t& j) const
{
    // On verifie d'abord que on va pas essayer d'acceder a des indices out of range :

    if ((plateau.getMatrice()[i][j])->getCouleur() != couleurs[0]) return false;

    size_t index = 1;
    for (auto& coord : indicesMotif) {
        if (coord[0] > plateau.getNbLignes() || coord[1] > plateau.getNbColonnes()) {
            return false;
        }
        else if ((plateau.getMatrice()[i + coord[0]][j + coord[1]])->getCouleur() == couleurs[index]) {
            index += 1;
        }
        else return false;
    }

    return true;
}

// Cette methode va nous permettre d'eviter que l'on compte des motifs en trop
// Exemple : avoir une diag de 3 cartes de couleur bleu -> si c'est pas verifier si on une suite de 4 cartes en diag de la bonne couleur
// la condition sera verifie 2 fois au lieu de 1 fois (car dans ces 4 cartes en diag on peut trouver deux fois le motif)
// il faut donc faire attention a bien verifier que une carte ne soit pas considerer dans deux motifs
// On va donc faire une matrice pour savoir combien de fois une carte est implique dans des motifs. Seuls celles qui apparaissent une fois dans
// le motif sera considere pour le comptage de points
vector<vector<size_t>> ConditionScoreMotif::matriceOccCarteDansMotif(const Plateau& plateau) const
{
    //On cree la matrice de meme taille que le plateau (avec des 0 partout)
    vector<vector<size_t>> matriceOcc;
    for (size_t i = 0; i < plateau.getNbLignes(); i++) {
        matriceOcc.push_back(vector<size_t>());          // crée la ligne i
        for (size_t j = 0; j < plateau.getNbColonnes(); j++) {
            matriceOcc[i].push_back(0);
        }
    }

    //On parcours le plateau et on incremente les coordonnees qui font partie d'un motif
    for (size_t i = 0; i < plateau.getNbLignes(); i++) {
        for (size_t j = 0; j < plateau.getNbColonnes(); j++) {
            //Puisque toutes les cartes possedent des CoinHG on va se baser sur eux (choix arbitraire)
            if (dynamic_cast<const CoinHG*>(plateau.getMatrice()[i][j]) && verifConditionMotif(plateau, i, j)) {
                matriceOcc[i][j] += 1;

                for (auto& coord : indicesMotif) {
                    matriceOcc[ i + coord[0] ][j + coord[1] ] += 1;
                }
            }
        }

    }

    return matriceOcc;

}


std::size_t ConditionScoreMotif::calculerPoints(const Plateau& plateau) const {
    size_t nbPointsGagne = 0;
    vector<vector<size_t>> matriceOcc = matriceOccCarteDansMotif(plateau);

    for (vector<size_t>& occurences : matriceOcc) {
        for (size_t& occurence : occurences) {
            if (occurence == 1) {
                nbPointsGagne += coeff_points;
            }
        }
    }

    return nbPointsGagne;
}







