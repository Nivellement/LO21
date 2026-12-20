#include <iostream>

#include "manager.h"
using namespace Codex;

void afficherTitre() {
    std::cout << R"(
 _________            .___                 _______          __                      .__  .__
\_   ___ \  ____   __| _/____ ___  ___     \      \ _____ _/  |_ __ ______________  |  | |__| ______
/    \  \/ /  _ \ / __ |/ __ \\  \/  /     /   |   \\__  \\   __\  |  \_  __ \__  \ |  | |  |/  ___/
\     \___(  <_> ) /_/ \  ___/ >    <     /    |    \/ __ \|  | |  |  /|  | \// __ \|  |_|  |\___ \
 \______  /\____/\____ |\___  >__/\_ \    \____|__  (____  /__| |____/ |__|  (____  /____/__/____  >
        \/            \/    \/      \/            \/     \/                       \/             \/
)" << std::endl;
}
int main()
{
    /*
    cout << "Hello world!" << endl;

    try {
        // 1. Carte de départ (la ressource et le milieu sont sur le verso)
        CoinHG rhg(RessourceType::Vide);   CoinHD rhd(RessourceType::Insecte);
        CoinBG rbg(RessourceType::Loup); CoinBD rbd(RessourceType::Vide);
        CoinHG vhg; CoinHD vhd; CoinBG vbg; CoinBD vbd;
        Milieu mDepart;
        vector<Milieu> rm{mDepart}, vm;
        CarteDepart depart(0, Couleur::Vert, vhg, vhd, vbg, vbd, rhg, rhd, rbg, rbd, vm, rm);


        Plateau p(depart, Face::Recto);
        cout << "=== Apres la carte de depart ===\n";
        p.afficher(cout);


        // 2. Cartes à ajouter
        CoinHG vhg1(RessourceType::Vide);   CoinHD vhd1(RessourceType::Insecte);
        CoinBG vbg1(RessourceType::Loup); CoinBD vbd1(RessourceType::Vide);
        CoinHG rhg1; CoinHD rhd1; CoinBG rbg1; CoinBD rbd1;
        Milieu mDepart1;
        vector<Milieu> vm1{mDepart1}, rm1;

        CoinHG vhg2(RessourceType::Vide);   CoinHD vhd2(RessourceType::Insecte);
        CoinBG vbg2(RessourceType::Loup); CoinBD vbd2;
        CoinHG rhg2; CoinHD rhd2; CoinBG rbg2; CoinBD rbd2;
        Milieu mDepart2;
        vector<Milieu> vm2{mDepart2}, rm2;



        CarteRessource* c1 = new CarteRessource(1, Couleur::Bleu, vhg1, vhd1, vbg1, vbd1, rhg1, rhd1, rbg1, rbd1, vm1, rm1);
        CarteRessource* c2 = new CarteRessource(2, Couleur::Rouge, vhg2, vhd2, vbg2, vbd2, rhg2, rhd2, rbg2, rbd2, vm2, rm2);

        // HYPOTHESE : (i, j) = case du plateau visée par la carte.
        // A adapter selon ce que fait vraiment peutAjouterCarte / ajouterCarte.
        //Matrice dynamique : la carte de depart commence en (0,0)-(2,2).
        //c1 sur son coin HG (0,0) -> la matrice grandit de 2 en haut et a gauche, donc son coin BD passe de (2,2) a (4,4)
        const size_t i1 = 0, j1 = 0;
        const size_t i2 = 4, j2 = 4;
        
        // 3. Ajout valide
        if (p.peutAjouterCarte(*c1, Face::Verso, i1, j1)) {
            p.ajouterCarte(*c1, Face::Verso, i1, j1);
            cout << "\n=== Apres ajout de c1 en (" << i1 << "," << j1 << ") ===\n";
        } else {
            cout << "\nc1 refusee en (" << i1 << "," << j1 << ")\n";
        }
        p.afficher(cout);

        // 4. Ajout de c2
        if (p.peutAjouterCarte(*c2, Face::Verso, i2, j2)) {
            p.ajouterCarte(*c2, Face::Verso, i2, j2);
            cout << "\n=== Apres ajout de c2 en (" << i2 << "," << j2 << ") ===\n";
        } else {
            cout << "\nc2 refusee en (" << i2 << "," << j2 << ")\n";
        }
        p.afficher(cout);

        // 5. Cas qui doit être refusé : case déjà occupée par la carte de départ
        cout << "\nAjout sur la case de depart (doit etre refuse) : "
             << (p.peutAjouterCarte(*c1, Face::Verso, 3, 3) ? "ACCEPTE (bug ?)" : "refuse (ok)")
             << '\n';

        c1 -> afficherVerso(cout);
        delete c1;
        delete c2;

    }
    catch (const CarteException& e) {
        cerr << "Erreur carte : " << e.getInfo() << '\n';
        return 1;
    }

    */


    afficherTitre();

    cout << "Mode de jeu (0 = solo contre Tybor, 1 = multijoueur) : ";
    int mode;
    cin >> mode;
    if (mode == 0) {
        string nomSolo;
        cout << "Entrer ton nom : ";
        cin >> nomSolo;
        cout << "Difficulte (0 = facile, 1 = normal, 2 = difficile) : ";
        int niveau;
        cin >> niveau;
        Difficulte d = Difficulte::Normal;
        if (niveau == 0)
            d = Difficulte::Facile;
        else if (niveau == 2)
            d = Difficulte::Difficile;

        try {
            ManagerSolo manager_solo(nomSolo, d);
            manager_solo.jouerPartie();
        }
        catch (const ManagerException& e) {
            cout << "\nPartie arretee : " << e.getInfo() << endl;
        }
        catch (const TyborException& e) {
            cout << "\nPartie arretee : " << e.getInfo() << endl;
        }
        return 0;
    }

    size_t i = 0;
    bool fin = false;
    vector<string> noms;
    int choix;
    string nom;

    while (i < 4 && fin == false) {
        cout << "Entrer the nom : ";
        cin >> nom;
        std::cout << std::endl;
        noms.push_back(nom);
        if (i >= 1) {
            cout << "Souhaitez-vous encore ajouter des joueurs ( 0 = NON, 1 = OUI) : ";
            cin >> choix;
            if (choix == 0) {
                fin = true;
            }
        }
        i++;
    }

    try {
        ManagerMulti manager_multi(noms);
        manager_multi.jouerPartie();
    }
    catch (const ManagerException& e) {
        cout << "\nPartie arretee : " << e.getInfo() << endl;
    }

    return 0;
}
