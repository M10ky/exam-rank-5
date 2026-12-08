// ============================================================================
// set.hpp  —  FICHIER À RENDRE (partie 2)
// ----------------------------------------------------------------------------
// Un "set" (ensemble) est comme un sac, MAIS SANS DOUBLONS.
// Idée : on "enveloppe" (wrap) un searchable_bag existant. Avant chaque insertion,
// on demande au sac s'il contient déjà la valeur (has). Si oui, on n'insère pas.
// ============================================================================
#pragma once

#include "searchable_bag.hpp"

class set
{
private:
	// Pointeur vers le sac qu'on enveloppe.
	// Le set NE POSSÈDE PAS le sac : il ne le crée pas et ne le détruit pas
	// (dans le main, c'est le main qui fait new / delete).
	// On utilise un pointeur plutôt qu'une référence pour pouvoir écrire un
	// constructeur par défaut et un operator= (une référence ne peut pas être "réassignée").
	searchable_bag *bag;

public:
	// --- Forme canonique orthodoxe ---
	set();                              // set vide qui n'enveloppe aucun sac (bag = NULL)
	set(const set &src);                // copie : les deux set enveloppent le MÊME sac
	set &operator=(const set &src);
	~set();

	// Constructeur principal, utilisé par le main : "set sa(*a);"
	set(searchable_bag &b);

	// Les mêmes fonctions qu'un sac, mais en garantissant l'absence de doublons.
	void insert(int value);
	void insert(int *values, int count);
	void print() const;
	void clear();
	bool has(int value) const;

	// Accès au sac enveloppé (le main appelle "sa.get_bag().print()").
	// Deux versions : une pour un set normal, une pour un set const.
	searchable_bag &get_bag();
	const searchable_bag &get_bag() const;
};
