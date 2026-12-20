//
// Created by Victor Pottier on 05/12/2026.
//


#include "jeu.h"

#include "carte/ConditionScore.h"

using namespace Codex;

/*
CartePlacement( int i, const Couleur& c, CoinHG& vhg, CoinHD& vhd, CoinBG& vbg, CoinBD& vbd
        , CoinHG& rhg, CoinHD& rhd, CoinBG& rbg, CoinBD& rbd, vector<Milieu>& vm, vector<Milieu>& rm); // v = verso, r = recto

CarteRessource(const int i, const Couleur& c, CoinHG& vhg, CoinHD& vhd, CoinBG& vbg, CoinBD& vbd
        , CoinHG& rhg, CoinHD& rhd, CoinBG& rbg, CoinBD& rbd, vector<Milieu>& vm, vector<Milieu>& rm) : CartePlacement(i, c, vhg, vhd, vbg, vbd, rhg, rhd, rbg, rbd, vm, rm){}


enum class Couleur {Vert, Rouge, Bleu, Violet, NaN};

explicit Coin() : ressource(RessourceType::Vide), objet(nullptr), couleur(Couleur::NaN) {}

 // Coin un constructeur pour chaque possibilité de coin faisable. Le bon sera appeler automatiquement.
explicit Coin(const RessourceType& r) : ressource(r), objet(nullptr), couleur(Couleur::NaN) {}
explicit Coin(Objet& o) : ressource(RessourceType::NaN), objet(&o), couleur(Couleur::NaN) {}

 CarteDepart(const int i, const Couleur& c, CoinHG& vhg, CoinHD& vhd, CoinBG& vbg, CoinBD& vbd
        , CoinHG& rhg, CoinHD& rhd, CoinBG& rbg, CoinBD& rbd, vector<Milieu>& vm, vector<Milieu>& rm) : CartePlacement(i, c, vhg, vhd, vbg, vbd, rhg, rhd


CarteObjectif(int i, const ConditionScore* condition,
                  int p, TypeObjectif t);

*/


Jeu::Jeu() {

    // Raccourcis pour noms de ressources (contenu des coins)
    const RessourceType CHAMPI = RessourceType::Ch;
    const RessourceType INSECTE = RessourceType::Insecte;
    const RessourceType VEGETAL = RessourceType::Feuille;
    const RessourceType ANIMAL = RessourceType::Loup;
    const RessourceType VIDE = RessourceType::Vide;
    const RessourceType BLOQUE = RessourceType::NaN;
    const RessourceType ENCRIER = RessourceType::Encrier;
    const RessourceType MANUSCRIT = RessourceType::Manuscrit;
    const RessourceType PLUME = RessourceType::Plume;


    // Raccourcis pour noms de couleurs
    const Couleur R = Couleur::Rouge;
    const Couleur V = Couleur::Vert;
    const Couleur B = Couleur::Bleu;
    const Couleur M = Couleur::Violet;
    const Couleur NoColor = Couleur::NaN;

    //Cration des Coins :
    //
    // Raccourcis pour les conditions de scoring sur les cartes dorure et les cartes objectif
    const ConditionScoreDirect pts3 = ConditionScoreDirect(3);
    const ConditionScoreDirect pts5 = ConditionScoreDirect(5);
    const ConditionScoreRessource ComptePlumes = ConditionScoreRessource(1, {PLUME});
    const ConditionScoreRessource CompteEncriers = ConditionScoreRessource(1, {ENCRIER});
    const ConditionScoreRessource CompteManuscrits = ConditionScoreRessource(1, {MANUSCRIT});
    const ConditionScore& RCartes = ConditionScoreRecouvrement();

    // Cartes objectif à finaliser
    const ConditionScoreRessource paireManuscrits = ConditionScoreRessource(2, {MANUSCRIT});

    const ConditionScoreMotif condition_score_motif0(2,                                   // pts
    {{2, -2}, {4, -4}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Rouge, Couleur::Rouge}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif1(2,                                   // pts
    {{2, 2}, {4, 4}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Rouge, Couleur::Rouge, Couleur::Rouge}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif2(2,                                   // pts
    {{2, -2}, {4, -4}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Bleu, Couleur::Bleu, Couleur::Bleu}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif3(2,                                   // pts
    {{2, 2}, {4, 4}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Violet, Couleur::Violet, Couleur::Violet}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif4(3,                                   // pts
    {{3, 0}, {5, -2}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Rouge, Couleur::Rouge, Couleur::Vert}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif5(3,                                   // pts
    {{3, 0}, {5, 2}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Rouge, Couleur::Rouge, Couleur::Vert}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif6(3,                                   // pts
    {{2, -2}, {5, -2}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Rouge, Couleur::Bleu, Couleur::Bleu}      // couleurs : vector<Couleur>
    );

    const ConditionScoreMotif condition_score_motif7(3,                                   // pts
    {{2, 2}, {5, 2}},            // indices du motif : vector<array<size_t,2>>
    {Couleur::Bleu, Couleur::Violet, Couleur::Violet}      // couleurs : vector<Couleur>
    );

    const ConditionScoreRessource condition_score_motif8(2,                                   // pts
        {RessourceType::Ch, RessourceType::Ch, RessourceType::Ch}
    );

    const ConditionScoreRessource condition_score_motif9(2,                                   // pts
        {RessourceType::Feuille, RessourceType::Feuille, RessourceType::Feuille}
    );

    const ConditionScoreRessource condition_score_motif10(2,                                   // pts
        {RessourceType::Loup, RessourceType::Loup, RessourceType::Loup}
    );

    const ConditionScoreRessource condition_score_motif11(2,                                   // pts
        {RessourceType::Insecte, RessourceType::Insecte, RessourceType::Insecte}
    );

    const ConditionScoreRessource condition_score_motif12(3,                                   // pts
        {RessourceType::Plume, RessourceType::Encrier, RessourceType::Manuscrit}
    );

    const ConditionScoreRessource condition_score_motif13(2,                                   // pts
        {RessourceType::Manuscrit, RessourceType::Manuscrit}
    );

    const ConditionScoreRessource condition_score_motif14(2,                                   // pts
        {RessourceType::Encrier, RessourceType::Encrier}
    );

    const ConditionScoreRessource condition_score_motif15(2,                                   // pts
        {RessourceType::Plume, RessourceType::Plume}
    );
    // CARTES RESSOURCES

    // Cartes ressources VERTES
    cartesRessource[0] = new CarteRessource(0,V, CHAMPI, VEGETAL, BLOQUE, ENCRIER);
    cartesRessource[1] = new CarteRessource(1,V, VIDE, BLOQUE, VEGETAL, VEGETAL);
    cartesRessource[2] = new CarteRessource(2,V, BLOQUE, INSECTE, PLUME, VEGETAL);
    cartesRessource[3] = new CarteRessource(3,V, BLOQUE, VEGETAL, VIDE, VIDE, 1);
    cartesRessource[4] = new CarteRessource(4,V, BLOQUE, VEGETAL, VIDE, VEGETAL);
    cartesRessource[5] = new CarteRessource(5,V, VIDE, VIDE, BLOQUE, VEGETAL, 1);
    cartesRessource[6] = new CarteRessource(6,V, VEGETAL, VIDE, VEGETAL, BLOQUE);
    cartesRessource[7] = new CarteRessource(7,V, VEGETAL, VEGETAL, BLOQUE, VIDE);
    cartesRessource[8] = new CarteRessource(8,V, VIDE, VIDE, VEGETAL, BLOQUE, 1);
    cartesRessource[9] = new CarteRessource(9,V, MANUSCRIT, BLOQUE, VEGETAL, ANIMAL);

    // Cartes ressources ROUGE
    cartesRessource[10] = new CarteRessource(10,R, BLOQUE, PLUME, VEGETAL, CHAMPI);
    cartesRessource[11] = new CarteRessource(11,R, ENCRIER, CHAMPI, BLOQUE, ANIMAL);
    cartesRessource[12] = new CarteRessource(12,R, CHAMPI, BLOQUE, VIDE, VIDE, 1);
    cartesRessource[13] = new CarteRessource(13,R, BLOQUE, VIDE, CHAMPI, VIDE, 1);
    cartesRessource[14] = new CarteRessource(14,R, CHAMPI, CHAMPI, BLOQUE, VIDE);
    cartesRessource[15] = new CarteRessource(15,R, VIDE, CHAMPI, VIDE, BLOQUE, 1);
    cartesRessource[16] = new CarteRessource(16,R, CHAMPI, VIDE, CHAMPI, BLOQUE);
    cartesRessource[17] = new CarteRessource(17,R, CHAMPI, INSECTE, MANUSCRIT, BLOQUE);
    cartesRessource[18] = new CarteRessource(18,R, VIDE, BLOQUE, CHAMPI, CHAMPI);
    cartesRessource[19] = new CarteRessource(19,R, BLOQUE, CHAMPI, VIDE, CHAMPI);

    // Cartes ressources BLEU
    cartesRessource[20] = new CarteRessource(20,B, BLOQUE, INSECTE, ENCRIER, ANIMAL);
    cartesRessource[21] = new CarteRessource(21,B, ANIMAL, ANIMAL, VIDE, BLOQUE);
    cartesRessource[22] = new CarteRessource(22,B, VIDE, ANIMAL, BLOQUE, ANIMAL);
    cartesRessource[23] = new CarteRessource(23,B, PLUME, BLOQUE, ANIMAL, CHAMPI);
    cartesRessource[24] = new CarteRessource(24,B, VIDE, ANIMAL, VIDE, BLOQUE, 1);
    cartesRessource[25] = new CarteRessource(25,B, VEGETAL, ANIMAL, BLOQUE, MANUSCRIT);
    cartesRessource[26] = new CarteRessource(26,B, BLOQUE, VIDE, ANIMAL, ANIMAL);
    cartesRessource[27] = new CarteRessource(27,B, ANIMAL, BLOQUE, ANIMAL, VIDE);
    cartesRessource[28] = new CarteRessource(28,B, BLOQUE, VIDE, ANIMAL, VIDE, 1);
    cartesRessource[29] = new CarteRessource(29,B, VIDE, BLOQUE, VIDE, ANIMAL, 1);

    // Cartes ressources MAUVE
    cartesRessource[30] = new CarteRessource(30,M, INSECTE, VEGETAL, ENCRIER, BLOQUE);
    cartesRessource[31] = new CarteRessource(31,M, INSECTE, INSECTE, VIDE, BLOQUE);
    cartesRessource[32] = new CarteRessource(32,M, VIDE, VIDE, BLOQUE, INSECTE, 1);
    cartesRessource[33] = new CarteRessource(33,M, INSECTE, BLOQUE, INSECTE, VIDE);
    cartesRessource[34] = new CarteRessource(34,M, BLOQUE, VIDE, INSECTE, INSECTE);
    cartesRessource[35] = new CarteRessource(35,M, BLOQUE, INSECTE, VIDE, VIDE, 1);
    cartesRessource[36] = new CarteRessource(36,M, BLOQUE, PLUME, ANIMAL, INSECTE);
    cartesRessource[37] = new CarteRessource(37,M, INSECTE, BLOQUE, VIDE, VIDE, 1);
    cartesRessource[38] = new CarteRessource(38,M, VIDE, INSECTE, BLOQUE, INSECTE);
    cartesRessource[39] = new CarteRessource(39,M, MANUSCRIT, INSECTE, BLOQUE, CHAMPI);


    // CARTES DORURE

    // Cartes dorure VERTES
    cartesDorure[0] = new CarteDorure(40,V, BLOQUE, VIDE, VIDE, VIDE, RCartes, {VEGETAL, VEGETAL, VEGETAL, INSECTE});
    cartesDorure[1] = new CarteDorure(41,V, VIDE, BLOQUE, VIDE, VIDE, RCartes, {VEGETAL, VEGETAL, VEGETAL, CHAMPI});
    cartesDorure[2] = new CarteDorure(42,V, VIDE, VIDE, VIDE, BLOQUE, RCartes, {VEGETAL, VEGETAL, VEGETAL, ANIMAL});
    cartesDorure[3] = new CarteDorure(43,V, VIDE, MANUSCRIT, BLOQUE, VIDE, CompteManuscrits, {VEGETAL, VEGETAL, CHAMPI});
    cartesDorure[4] = new CarteDorure(44,V, MANUSCRIT, VIDE, BLOQUE, BLOQUE, pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[5] = new CarteDorure(45,V, VIDE, BLOQUE, PLUME, BLOQUE, pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[6] = new CarteDorure(46,V, PLUME, VIDE, VIDE, BLOQUE, ComptePlumes, {VEGETAL, VEGETAL, INSECTE});
    cartesDorure[7] = new CarteDorure(47,V, BLOQUE, ENCRIER, BLOQUE, VIDE, pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[8] = new CarteDorure(48,V, VIDE, BLOQUE, ENCRIER, VIDE, CompteEncriers, {VEGETAL, VEGETAL, ANIMAL});
    cartesDorure[9] = new CarteDorure(49,V, VIDE, VIDE, BLOQUE, BLOQUE, pts5, {VEGETAL, VEGETAL, VEGETAL, VEGETAL, VEGETAL});

    // Cartes dorure ROUGE
    cartesDorure[10] = new CarteDorure(50,R, VIDE, VIDE, VIDE, BLOQUE, RCartes, {CHAMPI, CHAMPI, CHAMPI, VEGETAL});
    cartesDorure[11] = new CarteDorure(51,R, VIDE, VIDE, BLOQUE, VIDE, RCartes, {CHAMPI, CHAMPI, CHAMPI, ANIMAL});
    cartesDorure[12] = new CarteDorure(52,R, VIDE, BLOQUE, VIDE, VIDE, RCartes, {CHAMPI, CHAMPI, CHAMPI, INSECTE});
    cartesDorure[13] = new CarteDorure(53,R, MANUSCRIT, VIDE, VIDE, BLOQUE, CompteManuscrits, {CHAMPI, CHAMPI, INSECTE});
    cartesDorure[14] = new CarteDorure(54,R, VIDE, ENCRIER, BLOQUE, VIDE, CompteEncriers, {CHAMPI, CHAMPI, VEGETAL});
    cartesDorure[15] = new CarteDorure(55,R, BLOQUE, VIDE, VIDE, PLUME, ComptePlumes, {CHAMPI, CHAMPI, ANIMAL});
    cartesDorure[16] = new CarteDorure(56,R, PLUME, VIDE, BLOQUE, BLOQUE, pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[17] = new CarteDorure(57,R, VIDE, BLOQUE, ENCRIER, BLOQUE, pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[18] = new CarteDorure(58,R, BLOQUE, MANUSCRIT, BLOQUE, VIDE, pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[19] = new CarteDorure(59,R, VIDE, BLOQUE, VIDE, BLOQUE, pts5, {CHAMPI, CHAMPI, CHAMPI, CHAMPI, CHAMPI});

    // Cartes dorure BLEU
    cartesDorure[20] = new CarteDorure(60,B, BLOQUE, VIDE, VIDE, MANUSCRIT, CompteManuscrits, {ANIMAL, ANIMAL, VEGETAL});
    cartesDorure[21] = new CarteDorure(61,B, VIDE, ENCRIER, BLOQUE, BLOQUE, pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[22] = new CarteDorure(62,B, BLOQUE, VIDE, BLOQUE, VIDE, pts5, {ANIMAL, ANIMAL, ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[23] = new CarteDorure(63,B, VIDE, BLOQUE, MANUSCRIT, BLOQUE, pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[24] = new CarteDorure(64,B, BLOQUE, VIDE, VIDE, VIDE, RCartes, {ANIMAL, ANIMAL, ANIMAL, VEGETAL});
    cartesDorure[25] = new CarteDorure(65,B, VIDE, BLOQUE, VIDE, VIDE, RCartes, {ANIMAL, ANIMAL, ANIMAL, CHAMPI});
    cartesDorure[26] = new CarteDorure(66,B, VIDE, VIDE, BLOQUE, VIDE, RCartes, {ANIMAL, ANIMAL, ANIMAL, INSECTE});
    cartesDorure[27] = new CarteDorure(67,B, VIDE, BLOQUE, PLUME, VIDE, ComptePlumes, {ANIMAL, ANIMAL, CHAMPI});
    cartesDorure[28] = new CarteDorure(68,B, BLOQUE, VIDE, BLOQUE, PLUME, pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[29] = new CarteDorure(69,B, ENCRIER, VIDE, VIDE, BLOQUE, CompteEncriers, {ANIMAL, ANIMAL, INSECTE});

    // Cartes dorure MAUVE
    cartesDorure[30] = new CarteDorure(70,M, VIDE, VIDE, VIDE, BLOQUE, RCartes, {INSECTE, INSECTE, INSECTE, VEGETAL});
    cartesDorure[31] = new CarteDorure(71,M, VIDE, BLOQUE, VIDE, VIDE, RCartes, {INSECTE, INSECTE, INSECTE, CHAMPI});
    cartesDorure[32] = new CarteDorure(72,M, VIDE, VIDE, BLOQUE, VIDE, RCartes, {INSECTE, INSECTE, INSECTE, ANIMAL});
    cartesDorure[33] = new CarteDorure(73,M, VIDE, PLUME, BLOQUE, VIDE, ComptePlumes, {INSECTE, INSECTE, VEGETAL});
    cartesDorure[34] = new CarteDorure(74,M, BLOQUE, VIDE, VIDE, ENCRIER, CompteEncriers, {INSECTE, INSECTE, CHAMPI});
    cartesDorure[35] = new CarteDorure(75,M, VIDE, BLOQUE, MANUSCRIT, VIDE, CompteManuscrits, {INSECTE, INSECTE, ANIMAL});
    cartesDorure[36] = new CarteDorure(76,M, VIDE, MANUSCRIT, BLOQUE, BLOQUE, pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[37] = new CarteDorure(77,M, ENCRIER, BLOQUE, VIDE, BLOQUE, pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[38] = new CarteDorure(78,M, BLOQUE, BLOQUE, PLUME, VIDE, pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[39] = new CarteDorure(79,M, VIDE, VIDE, BLOQUE, BLOQUE, pts5, {INSECTE, INSECTE, INSECTE, INSECTE, INSECTE});


    // CARTES DEPART
    cartesDepart[0] = new CarteDepart(80, NoColor, INSECTE, ANIMAL, CHAMPI, VEGETAL, VIDE, VIDE, VIDE, VIDE, {}, {VEGETAL, CHAMPI});
    cartesDepart[1] = new CarteDepart(81, NoColor, CHAMPI, ANIMAL, VEGETAL, INSECTE, VIDE, VIDE, BLOQUE, BLOQUE, {}, {VEGETAL, CHAMPI, ANIMAL});
    cartesDepart[2] = new CarteDepart(82, NoColor, VEGETAL, ANIMAL, CHAMPI, INSECTE, ANIMAL, VIDE, VIDE, CHAMPI, {}, {CHAMPI});
    cartesDepart[3] = new CarteDepart(83, NoColor, VEGETAL, INSECTE, ANIMAL, CHAMPI, VIDE, VIDE, VIDE, VIDE, {}, {ANIMAL, INSECTE});
    cartesDepart[4] = new CarteDepart(84, NoColor, CHAMPI, VEGETAL, INSECTE, ANIMAL, VIDE, VEGETAL, INSECTE, VIDE, {}, {INSECTE});
    cartesDepart[5] = new CarteDepart(85, NoColor, INSECTE, CHAMPI, VEGETAL, ANIMAL, VIDE, VIDE, BLOQUE, BLOQUE, {}, {VEGETAL, ANIMAL, INSECTE});


    // CARTES OBJECTIF : à finir
    cartesObjectif[0] = new CarteObjectif( 86,  &condition_score_motif0);
    cartesObjectif[1] = new CarteObjectif( 87,  &condition_score_motif1);
    cartesObjectif[2] = new CarteObjectif( 88,  &condition_score_motif2);
    cartesObjectif[3] = new CarteObjectif( 89,  &condition_score_motif3);
    cartesObjectif[4] = new CarteObjectif( 90,  &condition_score_motif4);
    cartesObjectif[5] = new CarteObjectif( 91,  &condition_score_motif5);
    cartesObjectif[6] = new CarteObjectif( 92,  &condition_score_motif6);
    cartesObjectif[7] = new CarteObjectif( 93,  &condition_score_motif7);
    cartesObjectif[8] = new CarteObjectif( 94,  &condition_score_motif8);
    cartesObjectif[9] = new CarteObjectif( 95,  &condition_score_motif9);
    cartesObjectif[10] = new CarteObjectif( 96,  &condition_score_motif10);
    cartesObjectif[11] = new CarteObjectif( 97,  &condition_score_motif11);
    cartesObjectif[12] = new CarteObjectif( 98,  &condition_score_motif12);
    cartesObjectif[13] = new CarteObjectif( 99,  &condition_score_motif13);
    cartesObjectif[14] = new CarteObjectif( 100,  &condition_score_motif14);
    cartesObjectif[15] = new CarteObjectif( 101,  &condition_score_motif15);


}


vector<const CarteRessource*> Jeu::getCartesRessource() const {
    vector<const CarteRessource*> vCartesRessources;
    size_t i = 0;
    while (i < 40 && cartesRessource[i] != nullptr) { //Je prefere mettre le != nullptr au cas ou mais normalement il est inutile
        vCartesRessources.push_back(cartesRessource[i]);
        i++;
    }

    return vCartesRessources;
}
vector<const CarteDorure*> Jeu::getCartesDorure() const {
    vector<const CarteDorure*> vCartesDorures;
    size_t i = 0;
    while (i < 40 && cartesDorure[i] != nullptr) { //Je prefere mettre le != nullptr au cas ou mais normalement il est inutile
        vCartesDorures.push_back(cartesDorure[i]);
        i++;
    }

    return vCartesDorures;
}
vector<const CarteDepart*> Jeu::getCartesDepart() const {
    vector<const CarteDepart*> vCartesDeparts;
    size_t i = 0;
    while (i < 6 && cartesDorure[i] != nullptr) { //Je prefere mettre le != nullptr au cas ou mais normalement il est inutile
        vCartesDeparts.push_back(cartesDepart[i]);
        i++;
    }

    return vCartesDeparts;
}

vector<const CarteObjectif*> Jeu::getCartesObjectif() const {
    vector<const CarteObjectif*> vCartesObjectifs;
    size_t i = 0;
    while (i < 16 && cartesDorure[i] != nullptr) { //Je prefere mettre le != nullptr au cas ou mais normalement il est inutile
        vCartesObjectifs.push_back(cartesObjectif[i]);
        i++;
    }

    return vCartesObjectifs;
}

Jeu::~Jeu() {
    size_t i = 0;

    while (i < 40 && cartesRessource[i] != nullptr) {
        delete cartesRessource[i];
        i++;
    }

    i = 0;
    while (i < 40 && cartesDorure[i] != nullptr) {
        delete cartesDorure[i];
    }

    i = 0;
    while (i < 6 && cartesDepart[i] != nullptr) {
        delete cartesDepart[i];
    }

    i = 0;
    while (i < 16 && cartesObjectif[i] != nullptr) {
        delete cartesObjectif[i];
    }
}
