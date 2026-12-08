// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// ============================================================================
#pragma once
#include "bag.hpp"

// Sac implémenté avec un ARBRE BINAIRE DE RECHERCHE (ABR / BST) :
// pour chaque noeud, les valeurs plus petites sont à gauche (l),
// les valeurs plus grandes ou égales sont à droite (r).
class tree_bag : virtual public bag
{
protected:
	struct node
	{
		node *l;    // fils gauche  (valeurs <  value)
		node *r;    // fils droit   (valeurs >= value)
		int value;  // valeur stockée dans ce noeud
	};
	node *tree;     // racine de l'arbre (NULL si l'arbre est vide)

public:
	tree_bag();
	tree_bag(const tree_bag &);
	tree_bag &operator=(const tree_bag &);
	virtual ~tree_bag();

	node *extract_tree();
	void set_tree(node *);

	virtual void insert(int);
	virtual void insert(int *array, int size);
	virtual void print() const;
	virtual void clear();

private:
	static void destroy_tree(node *);
	static void print_node(node *);
	static node *copy_node(node *);
};
