#ifndef PIOCHE_H_INCLUDED
#define PIOCHE_H_INCLUDED
#include "Carte.h"
#include "CarteObjectif.h"
using namespace std;

/*
 * RAPPEL : méthodes virtual
 *
 * - Sans virtual : la méthode appelée dépend du TYPE DU POINTEUR (Carte*).
 * - Avec virtual : elle dépend du TYPE RÉEL DE L'OBJET (CarteRessource, etc.).
 *   Ça ne marche que via un pointeur ou une référence.
 *
 * Quand mettre virtual ?
 *   - Comportement différent selon la classe fille (ex : afficher)  -> virtual
 *   - Chaque fille DOIT le fournir                                  -> virtual ... = 0
 *     (la classe devient abstraite, impossible à instancier)
 *   - Code identique pour toutes les filles (ex : getters)          -> méthode normale
 *   - Destructeur d'une classe de base                              -> TOUJOURS virtual
 *
 * Bonnes pratiques :
 *   - Mettre override dans les classes filles (le compilateur vérifie la signature).
 *   - La signature (paramètres et const) doit être identique à celle de la mère.
 *   - Un constructeur ou un attribut ne peut pas être virtual.
 *   - Ne pas appeler de méthode virtual dans un constructeur/destructeur.
 */

 /*
 * override demande au compilateur de vérifier que la méthode redéfinit bien une méthode virtual de la classe mère. 
 * Si ce n’est pas le cas, il refuse de compiler.
 */

class PiocheException{
    string info;

    public : 
        PiocheException(const string& i) : info(i) {}
        const string& getInfo() const {return info;}
};

class Pioche {
protected:
    vector< const Codex::Carte*> cartes;

    //Constructeur dans protected pour ne pas permettre d'etre instancie par n'importe qui
    explicit Pioche(const vector<const Codex::Carte*>& c) : cartes(c) { melanger(); } //J'utilise vector car il  nous permet de convertir CarteFille vers Carte
    //mais puisque ce sont des pointeurs on garde bien les informations propres a la classe fille
public:
    

    virtual ~Pioche() = default;
    bool estVide() const { return cartes.empty(); } //non virtual car identique pour chaque class fille
    virtual const Codex::Carte& piocher();
void melanger(); // ordre aleatoire, appele a la creation de la pioche
    void remettreAuFond(const Carte* c); //On ne souhaite pas que le pointeur de carte change d'adresse
    void afficher(ostream& f) const;
    const vector<const Codex::Carte*>& getCartes() const { return cartes; } // pour la sauvegarde (le dessus est la derniere carte)
};

class PiocheRessource : public Pioche {
public:
    explicit PiocheRessource(const std::vector<const Codex::CarteRessource*>& c)
        : Pioche(std::vector<const Codex::Carte*>(c.begin(), c.end())) {}

    const Codex::CarteRessource& piocher() override{
        return static_cast<const Codex::CarteRessource&>(Pioche::piocher()); //On peut utiliser un down_cast car ons ait que l'on des CarteRessource dans cette pioche
    }
    ~PiocheRessource() override = default;

};

class PiocheDorure : public Pioche {
public:
    explicit PiocheDorure(const std::vector<const Codex::CarteDorure*>& c)
    : Pioche(std::vector<const Codex::Carte*>(c.begin(), c.end())) {}

    const Codex::CarteDorure& piocher() override{
        return static_cast<const Codex::CarteDorure&>(Pioche::piocher()); //On peut utiliser un down_cast car ons ait que l'on des CarteDorure dans cette pioche
    }

    ~PiocheDorure() override = default;

};
class PiocheDepart : public Pioche {

public:
    explicit PiocheDepart(const std::vector<const Codex::CarteDepart*>& c)
    : Pioche(std::vector<const Codex::Carte*>(c.begin(), c.end())) {}

    const Codex::CarteDepart& piocher() override{
        return static_cast<const Codex::CarteDepart&>(Pioche::piocher()); //On peut utiliser un down_cast car ons ait que l'on des CarteDepart dans cette pioche
    }

    ~PiocheDepart() override = default;

};

class PiocheObjectif : public Pioche {

public:
    explicit PiocheObjectif(const std::vector<const CarteObjectif*>& c)
        : Pioche(std::vector<const Codex::Carte*>(c.begin(), c.end())) {}


    const CarteObjectif& piocher() override{
        return static_cast<const CarteObjectif&>(Pioche::piocher()); //On peut utiliser un down_cast car ons ait que l'on des CarteObjectif dans cette pioche
    }


    ~PiocheObjectif() override = default;

};
#endif // PIOCHE_H_INCLUDED
