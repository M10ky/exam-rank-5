// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// ============================================================================
#pragma once
#include "bag.hpp"

// Sac implémenté avec un TABLEAU dynamique.
class array_bag : virtual public bag
{
protected:          // "protected" : accessible depuis les classes filles (on en aura besoin pour has())
	int *data;      // tableau alloué avec new[]
	int size;       // nombre d'éléments dans le tableau

public:
	array_bag();
	array_bag(const array_bag &);
	array_bag &operator=(const array_bag &other);
	virtual ~array_bag();

	virtual void insert(int);
	virtual void insert(int *, int);
	virtual void print() const;
	virtual void clear();
};
