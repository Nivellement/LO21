#include <iostream>
#include <fstream>
#include <cstdio>
#include <memory>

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
 

    afficherTitre();

    // Reprise ou abandon d'une partie en cours (elle est sauvegardee au debut de chaque tour)
    if (std::ifstream(Manager::FICHIER_SAUVEGARDE)) {
        cout << "Une partie est en cours. La reprendre (1) ou l'abandonner (0) : ";
        string reponse;
        cin >> reponse;
        if (reponse != "0") {// on n'efface la partie que sur un 0 explicite
            try {
                std::unique_ptr<Manager> partie(Manager::charger(Manager::FICHIER_SAUVEGARDE));
                cout << "\nPartie reprise au tour " << partie->getTour() << ".\n";
                partie->jouerPartie();
            }
            catch (const ManagerException& e) {
                cout << "\nPartie arretee : " << e.getInfo() << endl;
            }
            catch (const TyborException& e) {
                cout << "\nPartie arretee : " << e.getInfo() << endl;
            }
            return 0;
        }
        std::remove(Manager::FICHIER_SAUVEGARDE.c_str());
    }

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
