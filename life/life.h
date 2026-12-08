/* ========================================================================== */
/* life.h                                                                     */
/* -------------------------------------------------------------------------- */
/* Jeu de la vie (Conway). Rappel des règles, appliquées à TOUTES les cases   */
/* en même temps à chaque itération :                                         */
/*   - une cellule VIVANTE avec 2 ou 3 voisines vivantes reste vivante,       */
/*     sinon elle meurt (isolement ou surpopulation) ;                        */
/*   - une cellule MORTE avec exactement 3 voisines vivantes naît.            */
/* Les "voisines" sont les 8 cases autour (horizontal, vertical, diagonales). */
/* ========================================================================== */
#ifndef LIFE_H
# define LIFE_H

# include <stdlib.h>   /* atoi, malloc, calloc, free */
# include <unistd.h>   /* read */
# include <stdio.h>    /* putchar */

/* Toutes les infos du plateau regroupées dans une structure. */
typedef struct s_board
{
	int		width;   /* nombre de colonnes */
	int		height;  /* nombre de lignes */
	char	*cells;  /* tableau 1D de width * height cases : 1 = vivante, 0 = morte.     */
	                 /* La case (x, y) est stockée à l'indice  y * width + x.             */
}	t_board;

#endif
