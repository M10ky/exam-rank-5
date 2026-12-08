// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// ============================================================================
#include "array_bag.hpp"
#include <iostream>
#include <cstddef>

array_bag::array_bag() : data(NULL), size(0) {}

array_bag::array_bag(const array_bag &src) : bag(), data(NULL), size(0)
{
	*this = src; // on réutilise l'opérateur d'affectation
}

array_bag &array_bag::operator=(const array_bag &other)
{
	if (this != &other)
	{
		clear();
		insert(other.data, other.size);
	}
	return *this;
}

array_bag::~array_bag()
{
	delete[] data;
}

void array_bag::insert(int item)
{
	// On crée un tableau plus grand d'une case, on recopie, on ajoute l'élément.
	int *tmp = new int[size + 1];
	for (int i = 0; i < size; i++)
		tmp[i] = data[i];
	tmp[size] = item;
	delete[] data;
	data = tmp;
	size++;
}

void array_bag::insert(int *items, int count)
{
	for (int i = 0; i < count; i++)
		insert(items[i]);
}

void array_bag::print() const
{
	for (int i = 0; i < size; i++)
		std::cout << data[i] << " ";
	std::cout << std::endl;
}

void array_bag::clear()
{
	delete[] data;
	data = NULL;
	size = 0;
}
