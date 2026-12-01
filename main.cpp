#include <iostream>
#include "carte/Carte.h"
#include "plateau.h"
using namespace Codex;

int main()
{
    cout << "Hello world!" << endl;

    try {
        // 1. Carte de départ (la ressource et le milieu sont sur le verso)
        CoinHG vhg(RessourceType::Ch);   CoinHD vhd(RessourceType::Pap);
        CoinBG vbg(RessourceType::Loup); CoinBD vbd;
        CoinHG rhg; CoinHD rhd; CoinBG rbg; CoinBD rbd;
        Milieu mDepart;
        vector<Milieu> vm{mDepart}, rm;
        CarteDepart depart(0, Couleur::Vert, vhg, vhd, vbg, vbd, rhg, rhd, rbg, rbd, vm, rm);


        Plateau p(depart, Face::Verso);
        cout << "=== Apres la carte de depart ===\n";
        p.afficher(cout);

        /*
        // 2. Cartes à ajouter
        CarteRessource* c1 = new CarteRessource(1, RessourceType::Ch, RessourceType::Vide,
                                           RessourceType::Pap, RessourceType::Loup, Couleur::Rouge);
        CarteRessource* c2 = fabriqueCarte(2, RessourceType::Loup, RessourceType::Ch,
                                           RessourceType::Vide, RessourceType::Pap, Couleur::Bleu);

        // HYPOTHESE : (i, j) = case du plateau visée par la carte.
        // A adapter selon ce que fait vraiment peutAjouterCarte / ajouterCarte.
        const size_t i1 = 51, j1 = 51;
        const size_t i2 = 52, j2 = 52;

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
             << (p.peutAjouterCarte(*c1, Face::Verso, 50, 50) ? "ACCEPTE (bug ?)" : "refuse (ok)")
             << '\n';

        delete c1;
        delete c2;
        */
    }
    catch (const CarteException& e) {
        cerr << "Erreur carte : " << e.getInfo() << '\n';
        return 1;
    }
    return 0;
}
