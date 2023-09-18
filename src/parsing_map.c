#include "../inc/cub3d.h"

int		ft_walls(t_cub *cub)
{
	int i;

	i = 0;
	while (i < cub->nblines)
	{
		if (cub->map[i][0] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (i < cub->nblines)
	{
		if (cub->map[i][cub->sizeline - 1] != '1')
			return (1);
		i++;
	}
	if (ft_walls_util(cub->map[0]) == 1)
		return (1);
	if (ft_walls_util(cub->map[cub->nblines - 1]) == 1)
		return (1);
	return (0);
}

int		ft_copy_map(char *str, t_cub *cub)
{
	static int	i;
	int			j;

	i = 0;
	j = 0;
	cub->map[i] = NULL;
	if (!(cub->map[i] = malloc(sizeof(char) * cub->sizeline + 1)))
		return (0);
	while (str[j] != '\0')
	{
		if (ft_depart(str[j], cub, i, j) == 1)
			cub->map[i][j] = '0';
		else if (str[j] == ' ')
			cub->map[i][j] = '1';
		else
			cub->map[i][j] = str[j];
		j++;
	}
	while (j <= (cub->sizeline - 1))
	{
		cub->map[i][j] = '1';
		j++;
	}
	cub->map[i][j] = '\0';
	i++;
	return (0);
}

int		ft_valid_map(char *str, t_cub *cub)
{
	int i;

	i = 0;
	if (!str)
		return (0);
	if (ft_charinstr(str, '1') == 1 || ft_charinstr(str, '0') == 1)
	{
		while (str[i] != '\0')
		{
			if (str[i] != ' ' && str[i] != '0' && str[i] != '1' \
					&& str[i] != '2' && str[i] != 'N' && str[i] != 'S' \
					&& str[i] != 'E' && str[i] != 'W' && str[i] != '\n'
					&& str[i] != '\t')
			{
				if (cub->insidemap == 1)
					cub->errcharmap = 2;
				return (0);
			}
			i++;
		}
		return (1);
	}
	return (0);
}

void	ft_map(char *str, t_cub *cub)
{
	int			i;
	static int	snblines;
	static int	ssizeline;

	i = 0;	
	snblines = 0;
	ssizeline = 0;
	if (ft_valid_map(str, cub) == 1)
	{
		if (cub->f == -1 || cub->c == -1 || cub->no == NULL ||
				cub->so == NULL || cub->we == NULL ||
				cub->ea == NULL || cub->sp == NULL)
			cub->err = 2;
		if ((i = ft_strlen(str)) > ssizeline)
			ssizeline = i;
		snblines = snblines + 1;
	}
	cub->nblines = snblines;
	cub->sizeline = ssizeline;
}
