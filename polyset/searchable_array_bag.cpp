// ============================================================================
// searchable_array_bag.cpp  —  FICHIER À RENDRE (partie 1)
// ============================================================================
#include "searchable_array_bag.hpp"

// Constructeur par défaut.
// On appelle explicitement le constructeur de array_bag, qui met data = NULL et size = 0.
searchable_array_bag::searchable_array_bag() : array_bag()
{
}

// Constructeur par copie.
// On délègue la copie du tableau au constructeur par copie de array_bag,
// qui sait déjà dupliquer "data" et "size". On n'a rien d'autre à copier.
searchable_array_bag::searchable_array_bag(const searchable_array_bag &src)
	: bag(), array_bag(src), searchable_bag()
{
	// bag() : bag est une base VIRTUELLE, c'est donc la classe la plus "basse"
	// (nous) qui doit l'initialiser. Elle n'a pas de données, donc bag() suffit.
}

// Opérateur d'affectation : "a = b;"
searchable_array_bag &searchable_array_bag::operator=(const searchable_array_bag &src)
{
	if (this != &src)                 // protection contre l'auto-affectation (a = a;)
		array_bag::operator=(src);    // on réutilise l'affectation de array_bag (copie du tableau)
	return *this;                     // on renvoie l'objet lui-même pour permettre a = b = c;
}

// Destructeur.
// Rien à faire ici : le destructeur de array_bag est appelé automatiquement
// juste après, et c'est lui qui libère "data".
searchable_array_bag::~searchable_array_bag()
{
}

// Recherche d'une valeur dans le tableau.
bool searchable_array_bag::has(int value) const
{
	// On parcourt toutes les cases du tableau, de 0 à size - 1.
	// "data" et "size" sont accessibles car ils sont "protected" dans array_bag.
	for (int i = 0; i < size; i++)
	{
		if (data[i] == value)   // si la case contient la valeur cherchée...
			return true;        // ...on l'a trouvée, on s'arrête tout de suite.
	}
	return false;               // on a tout parcouru sans trouver : la valeur n'y est pas.
}
