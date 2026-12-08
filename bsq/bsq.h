/* ========================================================================== */
/* bsq.h  —  "Biggest SQuare" : trouver le plus grand carré sans obstacle.    */
/* ========================================================================== */
#ifndef BSQ_H
# define BSQ_H

# include <stdio.h>    /* FILE, fopen, fclose, getline, fputs, fprintf */
# include <stdlib.h>   /* malloc, calloc, free */

/* Toutes les informations d'une carte. */
typedef struct s_map
{
	int		rows;       /* nombre de lignes (donné sur la 1re ligne du fichier) */
	int		cols;       /* nombre de colonnes (longueur d'une ligne sans le '\n') */
	char	empty;      /* caractère "vide"     (ex : '.') */
	char	obstacle;   /* caractère "obstacle" (ex : 'o') */
	char	full;       /* caractère "plein"    (ex : 'x') pour dessiner le carré */
	char	**grid;     /* la carte : grid[ligne][colonne] */
}	t_map;

#endif
