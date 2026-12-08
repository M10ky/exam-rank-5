// ============================================================================
// searchable_array_bag.hpp  —  FICHIER À RENDRE (partie 1)
// ----------------------------------------------------------------------------
// But : un sac basé sur un tableau (array_bag) qui sait aussi chercher (has).
// ============================================================================
#pragma once                    // évite la double inclusion du fichier

#include "array_bag.hpp"        // on hérite de array_bag (le stockage en tableau)
#include "searchable_bag.hpp"   // on hérite de searchable_bag (l'interface avec has())

// On hérite des DEUX classes :
//  - array_bag      -> nous donne insert / print / clear déjà codés + les attributs data et size
//  - searchable_bag -> nous oblige à écrire la fonction has()
// Comme les deux héritent "virtual public bag", il n'y a qu'un seul "bag" dans l'objet.
class searchable_array_bag : public array_bag, public searchable_bag
{
public:
	// --- Forme canonique orthodoxe (Coplien) : les 4 fonctions obligatoires ---
	searchable_array_bag();                                              // 1. constructeur par défaut
	searchable_array_bag(const searchable_array_bag &src);               // 2. constructeur par copie
	searchable_array_bag &operator=(const searchable_array_bag &src);    // 3. opérateur d'affectation
	~searchable_array_bag();                                             // 4. destructeur

	// La seule vraie nouveauté : chercher une valeur.
	// "const" à la fin = cette fonction ne modifie pas l'objet
	// (obligatoire, car le main l'appelle sur un objet const : "tmp.has(1)").
	bool has(int value) const;
};
