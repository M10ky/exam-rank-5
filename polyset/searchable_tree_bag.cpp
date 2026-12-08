// ============================================================================
// searchable_tree_bag.cpp  —  FICHIER À RENDRE (partie 1)
// (le sujet l'écrit "searchable_tree_bg.cpp" : c'est une faute de frappe,
//  vérifie le nom attendu par la moulinette le jour de l'examen)
// ============================================================================
#include "searchable_tree_bag.hpp"
#include <cstddef>   // pour NULL

// Constructeur par défaut : tree_bag() met la racine "tree" à NULL (arbre vide).
searchable_tree_bag::searchable_tree_bag() : tree_bag()
{
}

// Constructeur par copie : tree_bag(src) duplique tout l'arbre (copie profonde).
searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag &src)
	: bag(), tree_bag(src), searchable_bag()
{
}

// Opérateur d'affectation : on délègue à tree_bag, qui détruit l'ancien arbre
// puis recopie celui de src.
searchable_tree_bag &searchable_tree_bag::operator=(const searchable_tree_bag &src)
{
	if (this != &src)
		tree_bag::operator=(src);
	return *this;
}

// Destructeur : le destructeur de tree_bag (appelé automatiquement après) libère l'arbre.
searchable_tree_bag::~searchable_tree_bag()
{
}

// Recherche dans un ARBRE BINAIRE DE RECHERCHE.
// Règle de l'arbre : à gauche les valeurs plus petites, à droite les plus grandes (ou égales).
// Donc à chaque noeud on sait de quel côté aller : pas besoin de tout parcourir.
bool searchable_tree_bag::has(int value) const
{
	node *current = tree;           // on part de la racine

	while (current != NULL)         // tant qu'on n'est pas "tombé" hors de l'arbre
	{
		if (value == current->value)        // trouvé !
			return true;
		else if (value < current->value)    // la valeur cherchée est plus petite :
			current = current->l;           //   elle ne peut être qu'à GAUCHE
		else                                // la valeur cherchée est plus grande :
			current = current->r;           //   elle ne peut être qu'à DROITE
	}
	return false;                   // on est arrivé sur NULL : la valeur n'existe pas
}
