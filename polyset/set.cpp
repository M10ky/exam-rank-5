// ============================================================================
// set.cpp  —  FICHIER À RENDRE (partie 2)
// ============================================================================
#include "set.hpp"
#include <cstddef>   // pour NULL

// Constructeur par défaut : on n'enveloppe encore aucun sac.
set::set() : bag(NULL)
{
}

// Constructeur par copie : on copie le POINTEUR.
// Les deux set travaillent donc sur le même sac (c'est un "wrapper", pas un propriétaire).
set::set(const set &src) : bag(src.bag)
{
}

// Affectation : même logique, on pointe vers le sac de src.
set &set::operator=(const set &src)
{
	if (this != &src)
		bag = src.bag;
	return *this;
}

// Destructeur : on NE fait PAS "delete bag", car ce n'est pas nous qui l'avons créé.
// (Si on le faisait, le main ferait un double delete -> crash.)
set::~set()
{
}

// Constructeur principal : on garde l'adresse du sac qu'on nous donne.
set::set(searchable_bag &b) : bag(&b)
{
}

// Insertion d'UNE valeur : c'est ici qu'on transforme le sac en ensemble.
void set::insert(int value)
{
	if (!bag->has(value))   // si la valeur n'est PAS déjà présente...
		bag->insert(value); // ...on l'ajoute. Sinon on ne fait rien : pas de doublon.
}

// Insertion d'un tableau : on insère chaque valeur une par une
// en passant par NOTRE insert(int), qui filtre les doublons.
// (Il ne faut surtout pas appeler bag->insert(values, count) directement,
//  sinon les doublons passeraient !)
void set::insert(int *values, int count)
{
	for (int i = 0; i < count; i++)
		insert(values[i]);
}

// Affichage : on délègue simplement au sac.
void set::print() const
{
	bag->print();
}

// Vider : on délègue au sac.
void set::clear()
{
	bag->clear();
}

// Recherche : on délègue au sac (c'est justement un searchable_bag).
bool set::has(int value) const
{
	return bag->has(value);
}

// Renvoie une référence vers le sac enveloppé (version non-const).
searchable_bag &set::get_bag()
{
	return *bag;
}

// Même chose pour un set const : on renvoie une référence const,
// pour qu'on ne puisse pas modifier le sac à travers un set const.
const searchable_bag &set::get_bag() const
{
	return *bag;
}
