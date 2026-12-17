//
// Created by Victor Pottier on 05/12/2026.
//


#include "jeu.h"

#include "ConditionScore.h"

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

    // Raccourcis pour les conditions de scoring sur les cartes dorure et les cartes objectif
    const ConditionScoreDirect pts3 = ConditionScoreDirect(3);
    const ConditionScoreDirect pts5 = ConditionScoreDirect(5);
    const ConditionScoreRessource ComptePlumes = ConditionScoreRessource(1, {PLUME});
    const ConditionScoreRessource CompteEncriers = ConditionScoreRessource(1, {ENCRIER});
    const ConditionScoreRessource CompteManuscrits = ConditionScoreRessource(1, {MANUSCRIT});
    const ConditionScore& RCartes = ConditionScoreRecouvrement();

    // Cartes objectif à finaliser
    const ConditionScoreRessource paireManuscrits = ConditionScoreRessource(2, {MANUSCRIT});


    // CARTES RESSOURCES

    // Cartes ressources VERTES
    cartesRessource[0] = new CarteRessource(0,V, CoinHG(CHAMPI), CoinHD(VEGETAL), CoinBG(BLOQUE), CoinBD(ENCRIER));
    cartesRessource[1] = new CarteRessource(1,V, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VEGETAL), CoinBD(VEGETAL));
    cartesRessource[2] = new CarteRessource(2,V, CoinHG(BLOQUE), CoinHD(INSECTE), CoinBG(PLUME), CoinBD(VEGETAL));
    cartesRessource[3] = new CarteRessource(3,V, CoinHG(BLOQUE), CoinHD(VEGETAL), CoinBG(VIDE), CoinBD(VIDE), 1);
    cartesRessource[4] = new CarteRessource(4,V, CoinHG(BLOQUE), CoinHD(VEGETAL), CoinBG(VIDE), CoinBD(VEGETAL));
    cartesRessource[5] = new CarteRessource(5,V, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(VEGETAL), 1);
    cartesRessource[6] = new CarteRessource(6,V, CoinHG(VEGETAL), CoinHD(VIDE), CoinBG(VEGETAL), CoinBD(BLOQUE));
    cartesRessource[7] = new CarteRessource(7,V, CoinHG(VEGETAL), CoinHD(VEGETAL), CoinBG(BLOQUE), CoinBD(VIDE));
    cartesRessource[8] = new CarteRessource(8,V, CoinHG(VIDE), CoinHD(VIDE), CoinBG(VEGETAL), CoinBD(BLOQUE), 1);
    cartesRessource[9] = new CarteRessource(9,V, CoinHG(MANUSCRIT), CoinHD(BLOQUE), CoinBG(VEGETAL), CoinBD(ANIMAL));

    // Cartes ressources ROUGE
    cartesRessource[10] = new CarteRessource(10,R, CoinHG(BLOQUE), CoinHD(PLUME), CoinBG(VEGETAL), CoinBD(CHAMPI));
    cartesRessource[11] = new CarteRessource(11,R, CoinHG(ENCRIER), CoinHD(CHAMPI), CoinBG(BLOQUE), CoinBD(ANIMAL));
    cartesRessource[12] = new CarteRessource(12,R, CoinHG(CHAMPI), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), 1);
    cartesRessource[13] = new CarteRessource(13,R, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(CHAMPI), CoinBD(VIDE), 1);
    cartesRessource[14] = new CarteRessource(14,R, CoinHG(CHAMPI), CoinHD(CHAMPI), CoinBG(BLOQUE), CoinBD(VIDE));
    cartesRessource[15] = new CarteRessource(15,R, CoinHG(VIDE), CoinHD(CHAMPI), CoinBG(VIDE), CoinBD(BLOQUE), 1);
    cartesRessource[16] = new CarteRessource(16,R, CoinHG(CHAMPI), CoinHD(VIDE), CoinBG(CHAMPI), CoinBD(BLOQUE));
    cartesRessource[17] = new CarteRessource(17,R, CoinHG(CHAMPI), CoinHD(INSECTE), CoinBG(MANUSCRIT), CoinBD(BLOQUE));
    cartesRessource[18] = new CarteRessource(18,R, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(CHAMPI), CoinBD(CHAMPI));
    cartesRessource[19] = new CarteRessource(19,R, CoinHG(BLOQUE), CoinHD(CHAMPI), CoinBG(VIDE), CoinBD(CHAMPI));

    // Cartes ressources BLEU
    cartesRessource[20] = new CarteRessource(20,B, CoinHG(BLOQUE), CoinHD(INSECTE), CoinBG(ENCRIER), CoinBD(ANIMAL));
    cartesRessource[21] = new CarteRessource(21,B, CoinHG(ANIMAL), CoinHD(ANIMAL), CoinBG(VIDE), CoinBD(BLOQUE));
    cartesRessource[22] = new CarteRessource(22,B, CoinHG(VIDE), CoinHD(ANIMAL), CoinBG(BLOQUE), CoinBD(ANIMAL));
    cartesRessource[23] = new CarteRessource(23,B, CoinHG(PLUME), CoinHD(BLOQUE), CoinBG(ANIMAL), CoinBD(CHAMPI));
    cartesRessource[24] = new CarteRessource(24,B, CoinHG(VIDE), CoinHD(ANIMAL), CoinBG(VIDE), CoinBD(BLOQUE), 1);
    cartesRessource[25] = new CarteRessource(25,B, CoinHG(VEGETAL), CoinHD(ANIMAL), CoinBG(BLOQUE), CoinBD(MANUSCRIT));
    cartesRessource[26] = new CarteRessource(26,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(ANIMAL), CoinBD(ANIMAL));
    cartesRessource[27] = new CarteRessource(27,B, CoinHG(ANIMAL), CoinHD(BLOQUE), CoinBG(ANIMAL), CoinBD(VIDE));
    cartesRessource[28] = new CarteRessource(28,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(ANIMAL), CoinBD(VIDE), 1);
    cartesRessource[29] = new CarteRessource(29,B, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(ANIMAL), 1);

    // Cartes ressources MAUVE
    cartesRessource[30] = new CarteRessource(30,M, CoinHG(INSECTE), CoinHD(VEGETAL), CoinBG(ENCRIER), CoinBD(BLOQUE));
    cartesRessource[31] = new CarteRessource(31,M, CoinHG(INSECTE), CoinHD(INSECTE), CoinBG(VIDE), CoinBD(BLOQUE));
    cartesRessource[32] = new CarteRessource(32,M, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(INSECTE), 1);
    cartesRessource[33] = new CarteRessource(33,M, CoinHG(INSECTE), CoinHD(BLOQUE), CoinBG(INSECTE), CoinBD(VIDE));
    cartesRessource[34] = new CarteRessource(34,M, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(INSECTE), CoinBD(INSECTE));
    cartesRessource[35] = new CarteRessource(35,M, CoinHG(BLOQUE), CoinHD(INSECTE), CoinBG(VIDE), CoinBD(VIDE), 1);
    cartesRessource[36] = new CarteRessource(36,M, CoinHG(BLOQUE), CoinHD(PLUME), CoinBG(ANIMAL), CoinBD(INSECTE));
    cartesRessource[37] = new CarteRessource(37,M, CoinHG(INSECTE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), 1);
    cartesRessource[38] = new CarteRessource(38,M, CoinHG(VIDE), CoinHD(INSECTE), CoinBG(BLOQUE), CoinBD(INSECTE));
    cartesRessource[39] = new CarteRessource(39,M, CoinHG(MANUSCRIT), CoinHD(INSECTE), CoinBG(BLOQUE), CoinBD(CHAMPI));


    // CARTES DORURE

    // Cartes dorure VERTES
    cartesDorure[0] = new CarteDorure(40,V, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {VEGETAL, VEGETAL, VEGETAL, INSECTE});
    cartesDorure[1] = new CarteDorure(41,V, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {VEGETAL, VEGETAL, VEGETAL, CHAMPI});
    cartesDorure[2] = new CarteDorure(42,V, CoinHG(VIDE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), RCartes, {VEGETAL, VEGETAL, VEGETAL, ANIMAL});
    cartesDorure[3] = new CarteDorure(43,V, CoinHG(VIDE), CoinHD(MANUSCRIT), CoinBG(BLOQUE), CoinBD(VIDE), CompteManuscrits, {VEGETAL, VEGETAL, CHAMPI});
    cartesDorure[4] = new CarteDorure(44,V, CoinHG(MANUSCRIT), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[5] = new CarteDorure(45,V, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(PLUME), CoinBD(BLOQUE), pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[6] = new CarteDorure(46,V, CoinHG(PLUME), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), ComptePlumes, {VEGETAL, VEGETAL, INSECTE});
    cartesDorure[7] = new CarteDorure(47,V, CoinHG(BLOQUE), CoinHD(ENCRIER), CoinBG(BLOQUE), CoinBD(VIDE), pts3, {VEGETAL, VEGETAL, VEGETAL});
    cartesDorure[8] = new CarteDorure(48,V, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(ENCRIER), CoinBD(VIDE), CompteEncriers, {VEGETAL, VEGETAL, ANIMAL});
    cartesDorure[9] = new CarteDorure(49,V, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), pts5, {VEGETAL, VEGETAL, VEGETAL, VEGETAL, VEGETAL});

    // Cartes dorure ROUGE
    cartesDorure[10] = new CarteDorure(50,R, CoinHG(VIDE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), RCartes, {CHAMPI, CHAMPI, CHAMPI, VEGETAL});
    cartesDorure[11] = new CarteDorure(51,R, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(VIDE), RCartes, {CHAMPI, CHAMPI, CHAMPI, ANIMAL});
    cartesDorure[12] = new CarteDorure(52,R, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {CHAMPI, CHAMPI, CHAMPI, INSECTE});
    cartesDorure[13] = new CarteDorure(53,R, CoinHG(MANUSCRIT), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), CompteManuscrits, {CHAMPI, CHAMPI, INSECTE});
    cartesDorure[14] = new CarteDorure(54,R, CoinHG(VIDE), CoinHD(ENCRIER), CoinBG(BLOQUE), CoinBD(VIDE), CompteEncriers, {CHAMPI, CHAMPI, VEGETAL});
    cartesDorure[15] = new CarteDorure(55,R, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(PLUME), ComptePlumes, {CHAMPI, CHAMPI, ANIMAL});
    cartesDorure[16] = new CarteDorure(56,R, CoinHG(PLUME), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[17] = new CarteDorure(57,R, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(ENCRIER), CoinBD(BLOQUE), pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[18] = new CarteDorure(58,R, CoinHG(BLOQUE), CoinHD(MANUSCRIT), CoinBG(BLOQUE), CoinBD(VIDE), pts3, {CHAMPI, CHAMPI, CHAMPI});
    cartesDorure[19] = new CarteDorure(59,R, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(BLOQUE), pts5, {CHAMPI, CHAMPI, CHAMPI, CHAMPI, CHAMPI});

    // Cartes dorure BLEU
    cartesDorure[20] = new CarteDorure(60,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(MANUSCRIT), CompteManuscrits, {ANIMAL, ANIMAL, VEGETAL});
    cartesDorure[21] = new CarteDorure(61,B, CoinHG(VIDE), CoinHD(ENCRIER), CoinBG(BLOQUE), CoinBD(BLOQUE), pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[22] = new CarteDorure(62,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(VIDE), pts5, {ANIMAL, ANIMAL, ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[23] = new CarteDorure(63,B, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(MANUSCRIT), CoinBD(BLOQUE), pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[24] = new CarteDorure(64,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {ANIMAL, ANIMAL, ANIMAL, VEGETAL});
    cartesDorure[25] = new CarteDorure(65,B, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {ANIMAL, ANIMAL, ANIMAL, CHAMPI});
    cartesDorure[26] = new CarteDorure(66,B, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(VIDE), RCartes, {ANIMAL, ANIMAL, ANIMAL, INSECTE});
    cartesDorure[27] = new CarteDorure(67,B, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(PLUME), CoinBD(VIDE), ComptePlumes, {ANIMAL, ANIMAL, CHAMPI});
    cartesDorure[28] = new CarteDorure(68,B, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(PLUME), pts3, {ANIMAL, ANIMAL, ANIMAL});
    cartesDorure[29] = new CarteDorure(69,B, CoinHG(ENCRIER), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), CompteEncriers, {ANIMAL, ANIMAL, INSECTE});

    // Cartes dorure MAUVE
    cartesDorure[30] = new CarteDorure(70,M, CoinHG(VIDE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(BLOQUE), RCartes, {INSECTE, INSECTE, INSECTE, VEGETAL});
    cartesDorure[31] = new CarteDorure(71,M, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(VIDE), RCartes, {INSECTE, INSECTE, INSECTE, CHAMPI});
    cartesDorure[32] = new CarteDorure(72,M, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(VIDE), RCartes, {INSECTE, INSECTE, INSECTE, ANIMAL});
    cartesDorure[33] = new CarteDorure(73,M, CoinHG(VIDE), CoinHD(PLUME), CoinBG(BLOQUE), CoinBD(VIDE), ComptePlumes, {INSECTE, INSECTE, VEGETAL});
    cartesDorure[34] = new CarteDorure(74,M, CoinHG(BLOQUE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(ENCRIER), CompteEncriers, {INSECTE, INSECTE, CHAMPI});
    cartesDorure[35] = new CarteDorure(75,M, CoinHG(VIDE), CoinHD(BLOQUE), CoinBG(MANUSCRIT), CoinBD(VIDE), CompteManuscrits, {INSECTE, INSECTE, ANIMAL});
    cartesDorure[36] = new CarteDorure(76,M, CoinHG(VIDE), CoinHD(MANUSCRIT), CoinBG(BLOQUE), CoinBD(BLOQUE), pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[37] = new CarteDorure(77,M, CoinHG(ENCRIER), CoinHD(BLOQUE), CoinBG(VIDE), CoinBD(BLOQUE), pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[38] = new CarteDorure(78,M, CoinHG(BLOQUE), CoinHD(BLOQUE), CoinBG(PLUME), CoinBD(VIDE), pts3, {INSECTE, INSECTE, INSECTE});
    cartesDorure[39] = new CarteDorure(79,M, CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), pts5, {INSECTE, INSECTE, INSECTE, INSECTE, INSECTE});


    // CARTES DEPART
    cartesDepart[0] = new CarteDepart(80, NoColor, CoinHG(INSECTE), CoinHD(ANIMAL), CoinBG(CHAMPI), CoinBD(VEGETAL), CoinHG(VIDE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(VIDE), {}, {Milieu(VEGETAL), Milieu(CHAMPI)});
    cartesDepart[1] = new CarteDepart(81, NoColor, CoinHG(CHAMPI), CoinHD(ANIMAL), CoinBG(VEGETAL), CoinBD(INSECTE), CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), {}, {Milieu(VEGETAL), Milieu(CHAMPI), Milieu(ANIMAL)});
    cartesDepart[2] = new CarteDepart(82, NoColor, CoinHG(VEGETAL), CoinHD(ANIMAL), CoinBG(CHAMPI), CoinBD(INSECTE), CoinHG(ANIMAL), CoinHD(VIDE), CoinBG(VIDE), CoinBD(CHAMPI), {}, {Milieu(CHAMPI)});
    cartesDepart[3] = new CarteDepart(83, NoColor, CoinHG(VEGETAL), CoinHD(INSECTE), CoinBG(ANIMAL), CoinBD(CHAMPI), CoinHG(VIDE), CoinHD(VIDE), CoinBG(VIDE), CoinBD(VIDE), {}, {Milieu(ANIMAL), Milieu(INSECTE)});
    cartesDepart[4] = new CarteDepart(84, NoColor, CoinHG(CHAMPI), CoinHD(VEGETAL), CoinBG(INSECTE), CoinBD(ANIMAL), CoinHG(VIDE), CoinHD(VEGETAL), CoinBG(INSECTE), CoinBD(VIDE), {}, {Milieu(INSECTE)});
    cartesDepart[5] = new CarteDepart(85, NoColor, CoinHG(INSECTE), CoinHD(CHAMPI), CoinBG(VEGETAL), CoinBD(ANIMAL), CoinHG(VIDE), CoinHD(VIDE), CoinBG(BLOQUE), CoinBD(BLOQUE), {}, {Milieu(VEGETAL), Milieu(ANIMAL), Milieu(INSECTE)});


    // CARTES OBJECTIF : à finir

}
