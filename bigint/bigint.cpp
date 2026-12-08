// ============================================================================
// bigint.cpp
// ============================================================================
#include "bigint.hpp"

// ---------------------------------------------------------------------------
// Fonctions utilitaires privées
// ---------------------------------------------------------------------------

// Transforme un bigint en nombre "normal" pour savoir de combien décaler.
// Si le bigint est trop grand, on renvoie une très grande valeur : de toute façon
// décaler de plus que la longueur du nombre donne 0 (pour >>).
unsigned long bigint::toShift(const bigint &n)
{
	unsigned long res = 0;
	for (size_t i = 0; i < n._digits.size(); i++)
	{
		if (res > 100000000UL)            // garde-fou contre le dépassement
			return 100000000UL;
		res = res * 10 + (n._digits[i] - '0');   // lecture classique chiffre par chiffre
	}
	return res;
}

// ---------------------------------------------------------------------------
// Forme canonique
// ---------------------------------------------------------------------------

// Par défaut : le nombre 0.
bigint::bigint() : _digits("0")
{
}

// Depuis un unsigned int : on extrait les chiffres un par un.
// Exemple avec 1337 :
//   1337 % 10 = 7 -> "7",    1337 / 10 = 133
//    133 % 10 = 3 -> "37",    133 / 10 = 13
//     13 % 10 = 3 -> "337",    13 / 10 = 1
//      1 % 10 = 1 -> "1337",    1 / 10 = 0 -> fin
bigint::bigint(unsigned int n) : _digits("")
{
	if (n == 0)
		_digits = "0";
	while (n > 0)
	{
		// (n % 10) donne le dernier chiffre (0..9) ; + '0' le transforme en caractère ('0'..'9').
		// On l'insère AU DÉBUT de la chaîne car on lit les chiffres de droite à gauche.
		_digits.insert(_digits.begin(), static_cast<char>('0' + n % 10));
		n /= 10;   // on enlève le dernier chiffre
	}
}

// Copie : on copie simplement la chaîne.
bigint::bigint(const bigint &src) : _digits(src._digits)
{
}

bigint &bigint::operator=(const bigint &src)
{
	if (this != &src)
		_digits = src._digits;
	return *this;
}

// std::string se libère toute seule : rien à faire.
bigint::~bigint()
{
}

// ---------------------------------------------------------------------------
// Addition : comme à l'école, en colonnes, de droite à gauche, avec une retenue.
// ---------------------------------------------------------------------------
//      1 3 3 7
//   +      4 2
//   ----------
//      1 3 7 9
bigint bigint::operator+(const bigint &rhs) const
{
	const std::string &a = _digits;       // premier nombre
	const std::string &b = rhs._digits;   // deuxième nombre
	std::string result = "";              // résultat (construit de droite à gauche)

	int i = static_cast<int>(a.size()) - 1;   // index du dernier chiffre de a
	int j = static_cast<int>(b.size()) - 1;   // index du dernier chiffre de b
	int carry = 0;                            // la retenue

	// On continue tant qu'il reste des chiffres dans a OU dans b OU une retenue.
	while (i >= 0 || j >= 0 || carry)
	{
		int sum = carry;              // on commence avec la retenue précédente
		if (i >= 0)
			sum += a[i--] - '0';      // a[i] - '0' convertit le caractère '7' en entier 7
		if (j >= 0)
			sum += b[j--] - '0';
		carry = sum / 10;             // si sum >= 10, on retient 1
		// sum % 10 = le chiffre à écrire dans cette colonne. On l'ajoute au DÉBUT.
		result.insert(result.begin(), static_cast<char>('0' + sum % 10));
	}

	bigint res;               // vaut "0"
	res._digits = result;     // on remplace par le résultat calculé
	return res;
}

// a += b  revient à  a = a + b.
bigint &bigint::operator+=(const bigint &rhs)
{
	*this = *this + rhs;
	return *this;
}

// ++b : on ajoute 1 et on renvoie l'objet modifié.
bigint &bigint::operator++()
{
	*this += bigint(1);
	return *this;
}

// b++ : on renvoie l'ancienne valeur, mais l'objet est bien incrémenté.
bigint bigint::operator++(int)
{
	bigint old(*this);
	++(*this);
	return old;
}

// ---------------------------------------------------------------------------
// Décalages de chiffres
// ---------------------------------------------------------------------------

// x << n : multiplier par 10^n = ajouter n zéros à droite.
bigint bigint::operator<<(unsigned int n) const
{
	bigint res(*this);
	if (res._digits != "0")              // 0 << 5 doit rester "0", pas "000000"
		res._digits.append(n, '0');      // ajoute n caractères '0' à la fin
	return res;
}

// x >> n : diviser par 10^n (division entière) = enlever les n derniers chiffres.
bigint bigint::operator>>(unsigned int n) const
{
	bigint res(*this);
	if (n >= res._digits.size())         // on enlève tous les chiffres ou plus :
		res._digits = "0";               //   il ne reste rien, le résultat est 0
	else
		res._digits.erase(res._digits.size() - n);   // on coupe la fin de la chaîne
	return res;
}

// Les versions "=" réutilisent les versions ci-dessus.
bigint &bigint::operator<<=(unsigned int n)
{
	*this = *this << n;
	return *this;
}

bigint &bigint::operator>>=(unsigned int n)
{
	*this = *this >> n;
	return *this;
}

// Versions qui reçoivent un bigint : on le convertit en nombre et on réutilise le reste.
bigint bigint::operator<<(const bigint &n) const
{
	return *this << static_cast<unsigned int>(toShift(n));
}

bigint bigint::operator>>(const bigint &n) const
{
	return *this >> static_cast<unsigned int>(toShift(n));
}

bigint &bigint::operator<<=(const bigint &n)
{
	*this = *this << n;
	return *this;
}

bigint &bigint::operator>>=(const bigint &n)
{
	*this = *this >> n;
	return *this;
}

// ---------------------------------------------------------------------------
// Comparaisons
// ---------------------------------------------------------------------------

// a < b :
//  1) Comme il n'y a pas de zéros en tête, le nombre qui a le MOINS de chiffres est le plus petit
//     (99 < 100 car 2 chiffres < 3 chiffres).
//  2) S'ils ont la même longueur, la comparaison de chaînes (ordre alphabétique) marche,
//     car '0' < '1' < ... < '9' dans la table ASCII ("1337" < "1400").
bool bigint::operator<(const bigint &rhs) const
{
	if (_digits.size() != rhs._digits.size())
		return _digits.size() < rhs._digits.size();
	return _digits < rhs._digits;
}

// Toutes les autres comparaisons se déduisent de < :
bool bigint::operator>(const bigint &rhs) const
{
	return rhs < *this;          // a > b  <=>  b < a
}

bool bigint::operator<=(const bigint &rhs) const
{
	return !(rhs < *this);       // a <= b  <=>  pas (b < a)
}

bool bigint::operator>=(const bigint &rhs) const
{
	return !(*this < rhs);       // a >= b  <=>  pas (a < b)
}

bool bigint::operator==(const bigint &rhs) const
{
	return _digits == rhs._digits;   // même écriture = même nombre (grâce à la règle sans zéros en tête)
}

bool bigint::operator!=(const bigint &rhs) const
{
	return !(*this == rhs);
}

// ---------------------------------------------------------------------------
// Opérateurs avec un nombre à gauche
// Chacun transforme le nombre en bigint, puis réutilise l'opérateur membre.
// ---------------------------------------------------------------------------

bigint operator+(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) + rhs;      // 42 + a  ==  bigint(42) + a
}

bool operator<(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) < rhs;
}

bool operator>(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) > rhs;
}

bool operator<=(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) <= rhs;
}

bool operator>=(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) >= rhs;
}

bool operator==(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) == rhs;
}

bool operator!=(unsigned int lhs, const bigint &rhs)
{
	return bigint(lhs) != rhs;
}

// ---------------------------------------------------------------------------
// Affichage
// ---------------------------------------------------------------------------

const std::string &bigint::getDigits() const
{
	return _digits;
}

// On affiche la chaîne telle quelle : elle n'a jamais de zéros en tête.
std::ostream &operator<<(std::ostream &os, const bigint &n)
{
	os << n.getDigits();
	return os;
}
