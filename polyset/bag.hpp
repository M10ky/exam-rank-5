// ============================================================================
// FICHIER FOURNI PAR LE SUJET (reconstruit ici pour pouvoir compiler).
// Tu n'as PAS à le rendre ni à le modifier à l'examen.
// ============================================================================
#pragma once // empêche ce fichier d'être inclus deux fois dans la même compilation

// "bag" (sac) = une collection d'entiers où les DOUBLONS SONT AUTORISÉS.
// C'est une classe ABSTRAITE : toutes ses fonctions sont "= 0" (virtuelles pures),
// donc on ne peut pas faire "bag b;". Elle décrit seulement CE QU'UN SAC SAIT FAIRE.
class bag
{
public:
	virtual void insert(int) = 0;           // ajouter un entier dans le sac
	virtual void insert(int *, int) = 0;    // ajouter un tableau d'entiers (tableau, taille)
	virtual void print() const = 0;         // afficher le contenu du sac
	virtual void clear() = 0;               // vider le sac
	virtual ~bag() {}                       // destructeur virtuel : indispensable quand on
	                                        // fait "delete" via un pointeur de type bag*
};
