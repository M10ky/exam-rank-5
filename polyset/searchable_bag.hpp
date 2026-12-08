// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// ============================================================================
#pragma once
#include "bag.hpp"

// Un "searchable_bag" est un sac dans lequel on peut en plus CHERCHER une valeur.
// "virtual public bag" : héritage VIRTUEL. Pourquoi ? Parce que plus tard,
// searchable_array_bag héritera à la fois de array_bag ET de searchable_bag,
// qui héritent tous les deux de bag. Sans "virtual", l'objet contiendrait
// DEUX sous-objets bag (problème du "diamant"). Avec "virtual", il n'y en a qu'un.
class searchable_bag : virtual public bag
{
public:
	virtual bool has(int) const = 0; // renvoie true si la valeur est dans le sac
	virtual ~searchable_bag() {}
};
