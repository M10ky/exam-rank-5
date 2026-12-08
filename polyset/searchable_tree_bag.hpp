// ============================================================================
// searchable_tree_bag.hpp  —  FICHIER À RENDRE (partie 1)
// ----------------------------------------------------------------------------
// But : un sac basé sur un arbre binaire de recherche (tree_bag) qui sait chercher.
// ============================================================================
#pragma once

#include "tree_bag.hpp"         // stockage en arbre binaire de recherche
#include "searchable_bag.hpp"   // interface qui impose has()

// Même principe que searchable_array_bag, mais avec tree_bag.
class searchable_tree_bag : public tree_bag, public searchable_bag
{
public:
	// --- Forme canonique orthodoxe ---
	searchable_tree_bag();
	searchable_tree_bag(const searchable_tree_bag &src);
	searchable_tree_bag &operator=(const searchable_tree_bag &src);
	~searchable_tree_bag();

	// Recherche d'une valeur (const : ne modifie pas l'arbre).
	bool has(int value) const;
};
