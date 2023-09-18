#include "../inc/cub3d.h"

int		ft_strlen_dot(char *str)
{
	int j;
	int i;

	j = 0;
	i = 0;
	while (str[i] != '.')
		i++;
	while (str[i] != '\0')
	{
		i++;
		j++;
	}
	return (j);
}

int		ft_charinstr(char *str, char c)
{
	int i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int		ft_depart(char c, t_cub *cub, int i, int j)
{
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		if (cub->depart != 'x')
			cub->multiplayer = 1;
		cub->depart = c;
		cub->dx = i;
		cub->dy = j;
		return (1);
	}
	return (0);
}

int		ft_walls_util(char *str)
{
	int i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] != '1')
			return (1);
		i++;
	}
	return (0);
}

void	ft_init(t_cub *cub)
{
	cub->no = NULL;
	cub->so = NULL;
	cub->we = NULL;
	cub->ea = NULL;
	cub->sp = NULL;
	cub->f = -1;
	cub->c = -1;
	cub->rx = 0;
	cub->ry = 0;
	cub->nblines = 0;
	cub->sizeline = 0;
	cub->map = NULL;
	cub->dx = 0;
	cub->dy = 0;
	cub->multiplayer = 0;
	cub->blankline = 0;
	cub->insidemap = 0;
	cub->count = 0;
	cub->sum = 0;
	cub->errcharmap = 0;
	ft_init_map(cub);
}
