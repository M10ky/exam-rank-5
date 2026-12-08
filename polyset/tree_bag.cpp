// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// ============================================================================
#include "tree_bag.hpp"
#include <iostream>
#include <cstddef>

tree_bag::tree_bag() : tree(NULL) {}

tree_bag::tree_bag(const tree_bag &src) : bag(), tree(copy_node(src.tree)) {}

tree_bag &tree_bag::operator=(const tree_bag &src)
{
	if (this != &src)
	{
		destroy_tree(tree);
		tree = copy_node(src.tree);
	}
	return *this;
}

tree_bag::~tree_bag()
{
	destroy_tree(tree);
}

tree_bag::node *tree_bag::extract_tree()
{
	node *res = tree;
	tree = NULL;
	return res;
}

void tree_bag::set_tree(node *n)
{
	destroy_tree(tree);
	tree = n;
}

void tree_bag::insert(int value)
{
	node *n = new node;
	n->l = NULL;
	n->r = NULL;
	n->value = value;

	if (tree == NULL)
	{
		tree = n;
		return;
	}
	node *it = tree;
	while (true)
	{
		if (value < it->value)
		{
			if (it->l == NULL) { it->l = n; return; }
			it = it->l;
		}
		else
		{
			if (it->r == NULL) { it->r = n; return; }
			it = it->r;
		}
	}
}

void tree_bag::insert(int *array, int size)
{
	for (int i = 0; i < size; i++)
		insert(array[i]);
}

void tree_bag::print() const
{
	print_node(tree);
	std::cout << std::endl;
}

void tree_bag::clear()
{
	destroy_tree(tree);
	tree = NULL;
}

void tree_bag::destroy_tree(node *n)
{
	if (n == NULL)
		return;
	destroy_tree(n->l);
	destroy_tree(n->r);
	delete n;
}

void tree_bag::print_node(node *n)
{
	// parcours "infixe" (gauche, noeud, droite) => affiche les valeurs triées
	if (n == NULL)
		return;
	print_node(n->l);
	std::cout << n->value << " ";
	print_node(n->r);
}

tree_bag::node *tree_bag::copy_node(node *n)
{
	if (n == NULL)
		return NULL;
	node *res = new node;
	res->value = n->value;
	res->l = copy_node(n->l);
	res->r = copy_node(n->r);
	return res;
}
