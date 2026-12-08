// ============================================================================
// vect2.hpp
// ----------------------------------------------------------------------------
// Un vecteur mathématique à 2 dimensions contenant des int : (x, y).
// On doit pouvoir : additionner, soustraire, multiplier par un nombre (scalaire),
// accéder aux composantes avec [0] et [1], comparer, incrémenter, afficher.
// ============================================================================
#ifndef VECT2_HPP     // "garde d'inclusion" : si VECT2_HPP n'est pas encore défini...
#define VECT2_HPP     // ...on le définit, et on lit le fichier. La 2e fois, on saute tout.

#include <iostream>   // pour std::ostream (utilisé par operator<<)

class vect2
{
private:
	int _v[2];   // les deux composantes : _v[0] = x, _v[1] = y
	             // (un tableau rend operator[] très simple à écrire)

public:
	// ---------- Forme canonique orthodoxe ----------
	vect2();                              // vect2 v;        -> (0, 0)
	vect2(int x, int y);                  // vect2 v(1, 2);  -> (1, 2)
	vect2(const vect2 &src);              // vect2 v3(v2);   -> copie
	vect2 &operator=(const vect2 &src);   // v4 = v2;        -> affectation
	~vect2();

	// ---------- Accès aux composantes ----------
	// Deux versions :
	//  - non-const : renvoie une RÉFÉRENCE, pour pouvoir écrire  v1[1] = 12;
	//  - const     : utilisée sur un objet const (v3[1]), on ne peut que lire.
	int &operator[](int index);
	int operator[](int index) const;

	// ---------- Incrémentation / décrémentation (ajoute/retire 1 à x ET y) ----------
	vect2 &operator++();     // ++v : PRÉ-incrément, modifie puis renvoie le vecteur modifié
	vect2 operator++(int);   // v++ : POST-incrément, le "int" est un paramètre bidon qui sert
	                         //       juste à distinguer les deux versions. Renvoie l'ANCIENNE valeur.
	vect2 &operator--();     // --v
	vect2 operator--(int);   // v--

	// ---------- Opérateurs d'affectation composés (modifient l'objet) ----------
	vect2 &operator+=(const vect2 &rhs);   // v += w
	vect2 &operator-=(const vect2 &rhs);   // v -= w
	vect2 &operator*=(int scalar);         // v *= 42

	// ---------- Opérateurs arithmétiques (créent un NOUVEAU vecteur) ----------
	// "const" à la fin : ils ne modifient pas le vecteur de gauche.
	vect2 operator+(const vect2 &rhs) const;   // v + w
	vect2 operator-(const vect2 &rhs) const;   // v - w
	vect2 operator*(int scalar) const;         // v * 2
	vect2 operator-() const;                   // -v  (moins "unaire" : opposé du vecteur)

	// ---------- Comparaisons ----------
	bool operator==(const vect2 &rhs) const;
	bool operator!=(const vect2 &rhs) const;
};

// Fonctions HORS de la classe :
// "3 * v2" : le nombre est à GAUCHE. Une fonction membre ne marche que si l'objet
// est à gauche, donc on doit écrire une fonction libre qui prend (int, vect2).
vect2 operator*(int scalar, const vect2 &v);

// Affichage : std::cout << v;  -> {x, y}
// Le flux est à gauche, donc c'est aussi une fonction libre.
std::ostream &operator<<(std::ostream &os, const vect2 &v);

#endif
