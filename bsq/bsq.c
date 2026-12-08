/* ========================================================================== */
/* bsq.c                                                                      */
/* Usage : ./bsq fichier1 [fichier2 ...]   ou   ./bsq < fichier               */
/* ========================================================================== */
#include "bsq.h"

/* -------------------------------------------------------------------------- */
/* Libère la carte : chaque ligne, puis le tableau de lignes.                 */
/* -------------------------------------------------------------------------- */
static void	free_map(t_map *m)
{
	int	i;

	if (!m->grid)
		return ;
	i = 0;
	while (i < m->rows)
	{
		free(m->grid[i]);   /* free(NULL) ne fait rien : sans danger si une ligne manque */
		i++;
	}
	free(m->grid);
	m->grid = NULL;
}

/* -------------------------------------------------------------------------- */
/* Lit et vérifie la 1re ligne : "<nombre> <vide> <obstacle> <plein>\n"       */
/* Exemple : "9 . o x\n".                                                     */
/* On la lit EN PARTANT DE LA FIN, car les caractères peuvent être des        */
/* chiffres ("10 1 2 3") : on ne pourrait pas savoir où s'arrête le nombre    */
/* en lisant de gauche à droite.                                              */
/* Renvoie 1 si la ligne est valide, 0 sinon.                                 */
/* -------------------------------------------------------------------------- */
static int	parse_header(FILE *f, t_map *m)
{
	char	*line;
	size_t	cap;
	ssize_t	len;
	int		i;

	line = NULL;
	cap = 0;
	len = getline(&line, &cap, f);    /* getline alloue "line" toute seule */
	/* Minimum possible : "1 a b c\n" = 8 caractères, et ça doit finir par '\n'. */
	if (len < 8 || line[len - 1] != '\n')
		return (free(line), 0);
	len--;                             /* on "oublie" le '\n' final */
	/* Positions depuis la fin : ... N ' ' vide ' ' obstacle ' ' plein */
	m->full = line[len - 1];
	m->obstacle = line[len - 3];
	m->empty = line[len - 5];
	if (line[len - 2] != ' ' || line[len - 4] != ' ' || line[len - 6] != ' ')
		return (free(line), 0);        /* les séparateurs doivent être des espaces */
	/* Les 3 caractères doivent être différents et imprimables (code 32 à 126). */
	if (m->empty == m->obstacle || m->empty == m->full || m->obstacle == m->full)
		return (free(line), 0);
	if (m->empty < 32 || m->empty > 126 || m->obstacle < 32 || m->obstacle > 126
		|| m->full < 32 || m->full > 126)
		return (free(line), 0);
	/* Tout ce qui est avant (indices 0 à len-7) doit être le nombre de lignes. */
	m->rows = 0;
	i = 0;
	while (i < len - 6)
	{
		if (line[i] < '0' || line[i] > '9')
			return (free(line), 0);        /* pas un chiffre => invalide */
		/* Protection : si le nombre dépasse la taille max d'un int (2147483647), */
		/* la carte est invalide (et on évite un dépassement de capacité).        */
		if (m->rows > (2147483647 - (line[i] - '0')) / 10)
			return (free(line), 0);
		m->rows = m->rows * 10 + (line[i] - '0');
		i++;
	}
	free(line);
	return (m->rows > 0);                  /* il faut au moins une ligne */
}

/* -------------------------------------------------------------------------- */
/* Lit les "rows" lignes de la carte et vérifie chacune d'elles.              */
/* Renvoie 1 si la carte est valide, 0 sinon.                                 */
/* -------------------------------------------------------------------------- */
static int	read_grid(FILE *f, t_map *m)
{
	char	*line;
	size_t	cap;
	ssize_t	len;
	int		r;
	int		c;

	m->grid = calloc(m->rows, sizeof(char *));  /* calloc : toutes les lignes à NULL */
	if (!m->grid)
		return (0);
	r = 0;
	while (r < m->rows)
	{
		line = NULL;
		cap = 0;
		len = getline(&line, &cap, f);
		/* Chaque ligne doit exister, contenir au moins 1 case, et finir par '\n'. */
		if (len < 2 || line[len - 1] != '\n')
			return (free(line), 0);
		line[len - 1] = '\0';                   /* on retire le '\n' */
		len--;
		if (r == 0)
			m->cols = len;                      /* la 1re ligne fixe la largeur... */
		else if (len != m->cols)
			return (free(line), 0);             /* ...toutes les autres doivent l'égaler */
		c = 0;
		while (c < len)                         /* seuls "vide" et "obstacle" sont permis */
		{
			if (line[c] != m->empty && line[c] != m->obstacle)
				return (free(line), 0);
			c++;
		}
		m->grid[r] = line;                      /* on garde la ligne (on la libérera plus tard) */
		r++;
	}
	/* Il ne doit rien y avoir après la dernière ligne annoncée. */
	line = NULL;
	cap = 0;
	len = getline(&line, &cap, f);
	free(line);
	return (len == -1);                         /* -1 = fin de fichier : parfait */
}

/* -------------------------------------------------------------------------- */
/* Trouve le plus grand carré et le dessine avec le caractère "plein".        */
/*                                                                            */
/* Méthode (programmation dynamique) :                                        */
/* dp[r][c] = taille du plus grand carré vide dont le coin BAS-DROIT est      */
/*            la case (r, c).                                                 */
/*  - si (r, c) est un obstacle           -> dp = 0                           */
/*  - si (r, c) est sur la 1re ligne/colonne -> dp = 1                        */
/*  - sinon -> dp = 1 + min(case du dessus, case de gauche, case en diagonale)*/
/*                                                                            */
/* Exemple : si les 3 voisins (haut, gauche, haut-gauche) valent 2, alors     */
/* on peut construire un carré de 3 qui finit sur (r, c).                     */
/*                                                                            */
/* On parcourt de haut en bas puis de gauche à droite et on ne remplace le    */
/* meilleur que si on trouve STRICTEMENT plus grand : en cas d'égalité on     */
/* garde donc le carré le plus haut, puis le plus à gauche (consigne).        */
/* Renvoie 0 si malloc échoue.                                                */
/* -------------------------------------------------------------------------- */
static int	solve(t_map *m)
{
	int	*dp;
	int	r;
	int	c;
	int	best;
	int	best_r;
	int	best_c;
	int	v;

	dp = malloc(sizeof(int) * m->rows * m->cols);   /* tableau 1D : dp[r * cols + c] */
	if (!dp)
		return (0);
	best = 0;
	best_r = 0;
	best_c = 0;
	r = -1;
	while (++r < m->rows)
	{
		c = -1;
		while (++c < m->cols)
		{
			if (m->grid[r][c] == m->obstacle)
				v = 0;                                  /* obstacle : aucun carré possible */
			else if (r == 0 || c == 0)
				v = 1;                                  /* bord : au mieux un carré de 1 */
			else
			{
				v = dp[(r - 1) * m->cols + c];          /* au-dessus */
				if (dp[r * m->cols + c - 1] < v)
					v = dp[r * m->cols + c - 1];        /* à gauche */
				if (dp[(r - 1) * m->cols + c - 1] < v)
					v = dp[(r - 1) * m->cols + c - 1];  /* en haut à gauche */
				v = v + 1;                              /* 1 + le minimum des trois */
			}
			dp[r * m->cols + c] = v;
			if (v > best)                               /* STRICTEMENT plus grand */
			{
				best = v;
				best_r = r;                             /* coin bas-droit du meilleur carré */
				best_c = c;
			}
		}
	}
	free(dp);
	/* On remplit le carré : de (best_r - best + 1, best_c - best + 1) à (best_r, best_c). */
	r = best_r - best;
	while (++r <= best_r)
	{
		c = best_c - best;
		while (++c <= best_c)
			m->grid[r][c] = m->full;
	}
	return (1);
}

/* -------------------------------------------------------------------------- */
/* Traite UNE carte depuis un flux déjà ouvert : lecture, résolution, affichage */
/* -------------------------------------------------------------------------- */
static void	process(FILE *f)
{
	t_map	m;
	int		r;

	m.grid = NULL;
	m.rows = 0;
	if (!parse_header(f, &m) || !read_grid(f, &m) || !solve(&m))
	{
		fprintf(stderr, "map error\n");     /* n'importe quelle erreur => "map error" */
		free_map(&m);
		return ;
	}
	r = 0;
	while (r < m.rows)
	{
		fputs(m.grid[r], stdout);           /* affiche la ligne... */
		fputs("\n", stdout);                /* ...et le retour à la ligne qu'on avait retiré */
		r++;
	}
	free_map(&m);
}

int	main(int argc, char **argv)
{
	FILE	*f;
	int		i;

	if (argc == 1)              /* aucun argument : on lit sur l'entrée standard */
	{
		process(stdin);
		return (0);
	}
	i = 1;
	while (i < argc)            /* sinon : chaque argument est un fichier de carte */
	{
		f = fopen(argv[i], "r");
		if (!f)
			fprintf(stderr, "map error\n");     /* fichier introuvable / illisible */
		else
		{
			process(f);
			fclose(f);
		}
		/* Plusieurs cartes : chaque résultat est suivi d'une ligne vide pour les séparer. */
		if (argc > 2)
			fputs("\n", stdout);
		i++;
	}
	return (0);
}
