//
// Created by Victor Pottier on 13/12/2026.
//

#include <iomanip>

#include "ConditionScore.h"
#include "Ressource.h"
#include <map>
#include <set>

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


ostream& ConditionScoreRessource::afficher(ostream& f) const {

    f << "| " << "\033[33m" ;
    size_t i =0;
    for (auto& r : ressources) {
        f << symbole(r);
        i++;
    }
    while (i<6) { f<< " "; i++;}
    f << "\033[0m";
    f << " |\n";
    f << "|        |\n";
    f << "|        |\n";

    return f;
}



ostream& ConditionScoreDirect::afficher(ostream& f) const {

    f << "| ";
    f << "\033[33m" << setw(3) << coeff_points << "pts "<<"\033[0m";

    f << " |\n";
    f << "|        |\n";
    f << "|        |\n";

    return f;
}

ostream& ConditionScoreRecouvrement::afficher(ostream& f) const {

    f << "| " << "\033[33m" << coeff_points << "pts/█"<<"\033[0m";
    f << " |\n";
    f << "|        |\n";
    f << "|        |\n";
    return f;
}

ostream& ConditionScoreMotif::afficher(ostream& f) const {
    constexpr size_t LARGEUR_INT = 8;       // caracteres visibles entre les deux '|'
    constexpr size_t LARGEUR_CELLULE = 2;   // une carte du motif = "██"
    constexpr size_t NB_LIGNES = 3;         // lignes de la carte reservees au contenu

    // 1. Toutes les cartes du motif : (ligne, colonne, couleur). La 1ere est en (0, 0).
    struct Cellule { int ligne; int colonne; Couleur couleur; };
    vector<Cellule> cellules;
    cellules.push_back({0, 0, couleurs[0]});
    for (size_t k = 0; k < indicesMotif.size(); k++)
        cellules.push_back({indicesMotif[k][0], indicesMotif[k][1], couleurs[k + 1]});

    // 2. Compression : on ne garde que les valeurs de ligne / colonne distinctes, triees.
    //    Le dessin ne depend donc pas de l'ecart exact entre deux cartes (2, 3, 4...).
    set<int> lignes, colonnes;
    for (const Cellule& c : cellules) { lignes.insert(c.ligne); colonnes.insert(c.colonne); }
    map<int, size_t> numLigne, numColonne;
    size_t n = 0;
    for (int l : lignes) numLigne[l] = n++;
    n = 0;
    for (int c : colonnes) numColonne[c] = n++;
    const size_t nbL = lignes.size(), nbC = colonnes.size();
    if (nbL > NB_LIGNES || nbC * LARGEUR_CELLULE > LARGEUR_INT)
        throw ConditionScoreException("Motif trop grand pour etre affiche sur une carte");

    // 3. Grille du dessin : nullptr = case vide, sinon adresse de la couleur de la carte
    vector<vector<const Couleur*>> grille(nbL, vector<const Couleur*>(nbC, nullptr));
    for (const Cellule& c : cellules)
        grille[numLigne[c.ligne]][numColonne[c.colonne]] = &c.couleur;

    // 4. Ecriture : toujours NB_LIGNES lignes, dessin centre
    const size_t margeGauche = (LARGEUR_INT - nbC * LARGEUR_CELLULE) / 2;
    const size_t margeHaut = (NB_LIGNES - nbL) / 2;
    for (size_t l = 0; l < NB_LIGNES; l++) {
        f << "|" << string(margeGauche, ' ');
        size_t visibles = margeGauche;                 // on compte les caracteres VISIBLES
        if (l >= margeHaut && l < margeHaut + nbL) {   // (les codes ANSI ne prennent pas de place)
            for (const Couleur* c : grille[l - margeHaut]) {
                if (c) f << ansi(*c) << "██" << "\033[0m";
                else   f << "  ";
                visibles += LARGEUR_CELLULE;
            }
        }
        f << string(LARGEUR_INT - visibles, ' ') << "|\n";
    }
    return f;
}
