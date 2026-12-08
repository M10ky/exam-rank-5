/* ========================================================================== */
/* life.c                                                                     */
/* Usage : ./life width height iterations   (le dessin arrive sur l'entrée)   */
/* ========================================================================== */
#include "life.h"

/* -------------------------------------------------------------------------- */
/* Renvoie 1 si la case (x, y) est vivante, 0 sinon.                          */
/* Toute case EN DEHORS du plateau est considérée morte (consigne du sujet).  */
/* -------------------------------------------------------------------------- */
static int	is_alive(t_board *b, int x, int y)
{
	if (x < 0 || y < 0 || x >= b->width || y >= b->height)
		return (0);                         /* hors du plateau => morte */
	return (b->cells[y * b->width + x]);    /* sinon on lit la case */
}

/* -------------------------------------------------------------------------- */
/* Compte les voisines vivantes de la case (x, y).                            */
/* On parcourt le carré 3x3 centré sur (x, y) en sautant la case du centre.   */
/* -------------------------------------------------------------------------- */
static int	count_neighbors(t_board *b, int x, int y)
{
	int	count;
	int	dx;
	int	dy;

	count = 0;
	dy = -1;
	while (dy <= 1)                         /* ligne du dessus, même ligne, ligne du dessous */
	{
		dx = -1;
		while (dx <= 1)                     /* colonne de gauche, même colonne, colonne de droite */
		{
			if (dx != 0 || dy != 0)         /* on ne compte pas la cellule elle-même */
				count += is_alive(b, x + dx, y + dy);
			dx++;
		}
		dy++;
	}
	return (count);
}

/* -------------------------------------------------------------------------- */
/* Lit les commandes sur l'entrée standard et dessine le plateau initial.     */
/* Le stylo part en haut à gauche (0, 0), levé (il ne dessine pas).           */
/*   w = haut, a = gauche, s = bas, d = droite, x = lever/baisser le stylo    */
/* Quand le stylo est baissé, chaque case où il se trouve devient vivante.    */
/* -------------------------------------------------------------------------- */
static void	draw(t_board *b)
{
	char	c;
	int		x;
	int		y;
	int		pen_down;

	x = 0;
	y = 0;
	pen_down = 0;
	/* read lit 1 caractère à la fois ; il renvoie 0 à la fin du fichier (EOF) */
	/* et -1 en cas d'erreur : dans les deux cas on arrête.                    */
	while (read(0, &c, 1) > 0)
	{
		/* Déplacements : on ne bouge que si on reste DANS le plateau. */
		if (c == 'w' && y > 0)
			y--;
		else if (c == 's' && y < b->height - 1)
			y++;
		else if (c == 'a' && x > 0)
			x--;
		else if (c == 'd' && x < b->width - 1)
			x++;
		else if (c == 'x')
			pen_down = !pen_down;           /* 0 devient 1, 1 devient 0 */
		/* Après chaque commande, si le stylo est baissé, on colorie la case actuelle. */
		/* (ça marque aussi la case de départ au moment où on baisse le stylo)        */
		if (pen_down)
			b->cells[y * b->width + x] = 1;
	}
}

/* -------------------------------------------------------------------------- */
/* Calcule UNE génération.                                                     */
/* Important : on écrit dans un NOUVEAU tableau. Si on modifiait le tableau   */
/* actuel au fur et à mesure, les cases déjà mises à jour fausseraient le     */
/* comptage des voisines des cases suivantes.                                 */
/* Renvoie 0 si malloc échoue, 1 sinon.                                       */
/* -------------------------------------------------------------------------- */
static int	step(t_board *b)
{
	char	*next;
	int		x;
	int		y;
	int		n;

	next = calloc(b->width * b->height, sizeof(char)); /* calloc met tout à 0 (mort) */
	if (!next)
		return (0);
	y = 0;
	while (y < b->height)
	{
		x = 0;
		while (x < b->width)
		{
			n = count_neighbors(b, x, y);
			if (is_alive(b, x, y) && (n == 2 || n == 3))
				next[y * b->width + x] = 1;         /* survie */
			else if (!is_alive(b, x, y) && n == 3)
				next[y * b->width + x] = 1;         /* naissance */
			/* sinon : reste à 0 (mort) grâce à calloc */
			x++;
		}
		y++;
	}
	free(b->cells);       /* on jette l'ancienne génération */
	b->cells = next;      /* la nouvelle devient la génération actuelle */
	return (1);
}

/* -------------------------------------------------------------------------- */
/* Affiche le plateau : 'O' pour vivante, ' ' pour morte, '\n' en fin de ligne */
/* -------------------------------------------------------------------------- */
static void	print_board(t_board *b)
{
	int	x;
	int	y;

	y = 0;
	while (y < b->height)
	{
		x = 0;
		while (x < b->width)
		{
			if (b->cells[y * b->width + x])
				putchar('O');
			else
				putchar(' ');
			x++;
		}
		putchar('\n');
		y++;
	}
}

int	main(int argc, char **argv)
{
	t_board	b;
	int		iterations;
	int		i;

	if (argc != 4)                      /* il faut exactement 3 arguments */
		return (1);
	b.width = atoi(argv[1]);
	b.height = atoi(argv[2]);
	iterations = atoi(argv[3]);
	if (b.width <= 0 || b.height <= 0 || iterations < 0)
		return (1);                     /* dimensions absurdes : on arrête */
	b.cells = calloc(b.width * b.height, sizeof(char)); /* plateau vide au départ */
	if (!b.cells)
		return (1);
	draw(&b);                           /* 1) dessiner avec les commandes de stdin */
	i = 0;
	while (i < iterations)              /* 2) faire tourner le jeu "iterations" fois */
	{
		if (!step(&b))
		{
			free(b.cells);
			return (1);
		}
		i++;
	}
	print_board(&b);                    /* 3) afficher le résultat */
	free(b.cells);
	return (0);
}
