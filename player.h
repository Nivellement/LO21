#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include "carte/carte.h"


namespace Codex {

	class Joueur {
	private:
		string nom;
		size_t score;
		vector<const CartePlacement*> mainCartes;
		const CarteObjectif* objectifSecret;
		Plateau plateau;
	public:
		const string& getNom() const { return nom; }
		const size_t getScore() const { return score; }
		const Plateau& getPlateau() const { return plateau; }
		const CarteObjectif& getCarteObjectif() const { return *objectifSecret; }
		const CartePlacement& getCarte(size_t numCarte) const { return mainCartes.at(numCarte); }

		// CHANGEMENT PAR RAPPORT A L'UML : jouerCarte se fait � partir d'un indice 0,1, ou 2, d�signant l'indice de la carte dans la main, plut�t qu'une carte de placement directement
		// pass�e en param�tre.
		void jouerCarte(size_t numCarte, const Position& pos, bool recto);
		size_t calculerScore();
		
	};


}

// AFFICHAGE INTERFACE : d�pend de la d�finition de cout<<(CartePlacement)
std::ostream& operator<<(std::ostream& f, const Codex::Plateau);

#endif // PLAYER_H_INCLUDED
