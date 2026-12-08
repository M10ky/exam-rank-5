// ============================================================================
// vect2.cpp
// ============================================================================
#include "vect2.hpp"

// ---------------------------------------------------------------------------
// Forme canonique
// ---------------------------------------------------------------------------

// Constructeur par défaut : vecteur nul (0, 0).
vect2::vect2()
{
	_v[0] = 0;
	_v[1] = 0;
}

// Constructeur avec valeurs : vect2(1, 2) -> x = 1, y = 2.
vect2::vect2(int x, int y)
{
	_v[0] = x;
	_v[1] = y;
}

// Constructeur par copie : on recopie les deux composantes de src.
vect2::vect2(const vect2 &src)
{
	_v[0] = src._v[0];
	_v[1] = src._v[1];
}

// Affectation : pareil que la copie, mais sur un objet qui existe déjà.
vect2 &vect2::operator=(const vect2 &src)
{
	if (this != &src)        // inutile de se recopier soi-même
	{
		_v[0] = src._v[0];
		_v[1] = src._v[1];
	}
	return *this;            // permet d'enchaîner : a = b = c;
}

// Destructeur : rien à libérer (pas de new dans cette classe).
vect2::~vect2()
{
}

// ---------------------------------------------------------------------------
// Accès aux composantes (pas de vérification des bornes, comme demandé)
// ---------------------------------------------------------------------------

// Version modifiable : renvoie une référence vers la case => "v[1] = 12" modifie le vecteur.
int &vect2::operator[](int index)
{
	return _v[index];
}

// Version lecture seule pour les objets const : renvoie une simple copie de la valeur.
int vect2::operator[](int index) const
{
	return _v[index];
}

// ---------------------------------------------------------------------------
// ++ et --
// ---------------------------------------------------------------------------

// ++v : on ajoute 1 à chaque composante, puis on renvoie le vecteur (déjà modifié).
vect2 &vect2::operator++()
{
	_v[0]++;
	_v[1]++;
	return *this;
}

// v++ : on garde une copie de l'ANCIENNE valeur, on incrémente, on renvoie la copie.
// C'est pour ça que "std::cout << v4++" affiche l'ancienne valeur.
vect2 vect2::operator++(int)
{
	vect2 old(*this);   // sauvegarde de l'état actuel
	++(*this);          // on réutilise le pré-incrément pour modifier l'objet
	return old;         // on renvoie l'ancien état (par VALEUR, car "old" est local)
}

// --v : on retire 1 à chaque composante.
vect2 &vect2::operator--()
{
	_v[0]--;
	_v[1]--;
	return *this;
}

// v-- : même logique que v++.
vect2 vect2::operator--(int)
{
	vect2 old(*this);
	--(*this);
	return old;
}

// ---------------------------------------------------------------------------
// +=, -=, *=  (modifient l'objet et le renvoient par référence)
// ---------------------------------------------------------------------------

// v += w : on ajoute composante par composante.
// Renvoyer une référence permet "v2 += v2 += v3" (le += de droite s'exécute d'abord).
vect2 &vect2::operator+=(const vect2 &rhs)
{
	_v[0] += rhs._v[0];
	_v[1] += rhs._v[1];
	return *this;
}

// v -= w
vect2 &vect2::operator-=(const vect2 &rhs)
{
	_v[0] -= rhs._v[0];
	_v[1] -= rhs._v[1];
	return *this;
}

// v *= k : chaque composante est multipliée par le nombre k.
vect2 &vect2::operator*=(int scalar)
{
	_v[0] *= scalar;
	_v[1] *= scalar;
	return *this;
}

// ---------------------------------------------------------------------------
// +, -, *, - unaire  (ne modifient rien, renvoient un NOUVEAU vecteur)
// Astuce : on fait une copie, puis on réutilise +=, -=, *= sur la copie.
// ---------------------------------------------------------------------------

vect2 vect2::operator+(const vect2 &rhs) const
{
	vect2 res(*this);   // copie de l'objet de gauche
	res += rhs;         // on ajoute celui de droite à la copie
	return res;         // l'objet de gauche n'a pas bougé
}

vect2 vect2::operator-(const vect2 &rhs) const
{
	vect2 res(*this);
	res -= rhs;
	return res;
}

vect2 vect2::operator*(int scalar) const
{
	vect2 res(*this);
	res *= scalar;
	return res;
}

// -v : l'opposé, (x, y) devient (-x, -y).
vect2 vect2::operator-() const
{
	return vect2(-_v[0], -_v[1]);
}

// ---------------------------------------------------------------------------
// Comparaisons
// ---------------------------------------------------------------------------

// Deux vecteurs sont égaux si leurs DEUX composantes sont égales.
bool vect2::operator==(const vect2 &rhs) const
{
	return _v[0] == rhs._v[0] && _v[1] == rhs._v[1];
}

// "différent" = le contraire de "égal" : on réutilise operator==.
bool vect2::operator!=(const vect2 &rhs) const
{
	return !(*this == rhs);
}

// ---------------------------------------------------------------------------
// Fonctions libres
// ---------------------------------------------------------------------------

// k * v : la multiplication est commutative, donc on renvoie simplement v * k.
vect2 operator*(int scalar, const vect2 &v)
{
	return v * scalar;
}

// Affichage au format {x, y}.
// On renvoie le flux pour pouvoir enchaîner : std::cout << v << std::endl;
std::ostream &operator<<(std::ostream &os, const vect2 &v)
{
	os << "{" << v[0] << ", " << v[1] << "}";
	return os;
}
