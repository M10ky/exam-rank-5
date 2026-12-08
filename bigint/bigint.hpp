// ============================================================================
// bigint.hpp
// ----------------------------------------------------------------------------
// Un entier NON SIGNÉ de taille illimitée ("bignum").
// Idée : au lieu de stocker le nombre dans un int (limité), on le stocke
// sous forme de CHAÎNE de chiffres : 1337 -> "1337".
// Une chaîne peut être aussi longue qu'on veut, donc le nombre aussi.
// ============================================================================
#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>   // std::ostream pour l'affichage
#include <string>     // std::string pour stocker les chiffres

class bigint
{
private:
	// Les chiffres du nombre, dans l'ordre d'écriture normal (le plus fort en premier).
	// Règle qu'on respecte TOUJOURS : pas de zéro inutile au début.
	// Le nombre zéro s'écrit "0" (et jamais "" ni "000").
	std::string _digits;

	// Convertit un bigint en nombre de positions de décalage (pour << et >> avec un bigint).
	static unsigned long toShift(const bigint &n);

public:
	// ---------- Forme canonique orthodoxe ----------
	bigint();                               // bigint c;      -> 0
	bigint(unsigned int n);                 // bigint b(21);  -> 21
	                                        // (pas "explicit" exprès : ça permet d'écrire
	                                        //  "bigint + 42", le 42 est converti tout seul)
	bigint(const bigint &src);              // bigint e(d);
	bigint &operator=(const bigint &src);
	~bigint();

	// ---------- Addition ----------
	bigint operator+(const bigint &rhs) const;   // a + b  -> nouveau bigint
	bigint &operator+=(const bigint &rhs);       // c += a -> modifie c
	bigint &operator++();                        // ++b
	bigint operator++(int);                      // b++

	// ---------- Décalage de chiffres ("digitshift") ----------
	// x << n : ajoute n zéros à droite        (42 << 3   == 42000)
	// x >> n : enlève les n derniers chiffres (1337 >> 2 == 13)
	// Une version avec un unsigned int, une version avec un bigint
	// (le main fait "d >>= (const bigint)2").
	bigint operator<<(unsigned int n) const;
	bigint operator>>(unsigned int n) const;
	bigint &operator<<=(unsigned int n);
	bigint &operator>>=(unsigned int n);
	bigint operator<<(const bigint &n) const;
	bigint operator>>(const bigint &n) const;
	bigint &operator<<=(const bigint &n);
	bigint &operator>>=(const bigint &n);

	// ---------- Comparaisons ----------
	bool operator<(const bigint &rhs) const;
	bool operator>(const bigint &rhs) const;
	bool operator<=(const bigint &rhs) const;
	bool operator>=(const bigint &rhs) const;
	bool operator==(const bigint &rhs) const;
	bool operator!=(const bigint &rhs) const;

	// Accès en lecture aux chiffres (utile pour l'affichage).
	const std::string &getDigits() const;
};

// Versions avec un NOMBRE À GAUCHE : "42 + a", "42 < a", ...
// Une fonction membre ne marche que si l'objet bigint est à gauche de l'opérateur,
// donc pour "42 + a" il faut une fonction libre qui prend (unsigned int, bigint).
bigint operator+(unsigned int lhs, const bigint &rhs);
bool operator<(unsigned int lhs, const bigint &rhs);
bool operator>(unsigned int lhs, const bigint &rhs);
bool operator<=(unsigned int lhs, const bigint &rhs);
bool operator>=(unsigned int lhs, const bigint &rhs);
bool operator==(unsigned int lhs, const bigint &rhs);
bool operator!=(unsigned int lhs, const bigint &rhs);

// Affichage : std::cout << b;
std::ostream &operator<<(std::ostream &os, const bigint &n);

#endif
