#include "carte/Carte.h"
#include  "CarteObjectif.h"


namespace Codex {


	class Jeu {
	private:
		const CarteRessource* cartesRessource[40];
		const CarteDorure* cartesDorure[40];
		const CarteDepart* cartesDepart[6];
		const CarteObjectif* cartesObjectif[16];
	public:

	// A REMPLIR : Forme canonique
		Jeu();
		Jeu(const Jeu&) = delete; //Pour le moment on ne va pas permettre la recopie du jeu
		~Jeu();
		Jeu& operator=(const Jeu&) =delete;

		const size_t getNbCartesRessource() const { return 40; }
		const size_t getNbCartesDorure() const { return 40; }
		const size_t getNbCartesDepart() const { return 6; }
		const size_t getNbCartesObjectif() const { return 16; }

		const CarteRessource* getCarteRessource(size_t i) const { return cartesRessource[i]; }
		const CarteDorure* getCarteDorure(size_t i) const { return cartesDorure[i]; }
		const CarteDepart* getCarteDepart(size_t i) const { return cartesDepart[i]; }
		const CarteObjectif* getCarteObjectif(size_t i) const { return cartesObjectif[i]; }
		vector<const CarteRessource*> getCartesRessource() const;
		vector<const CarteDorure*> getCartesDorure() const;
		vector<const CarteDepart*> getCartesDepart() const;
		vector<const CarteObjectif*> getCartesObjectif() const;
	};


}