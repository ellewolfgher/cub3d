#include "../inc/cub3d.h"

void	ft_init_map(t_cub *cub)
{
	cub->depart = 'x';
	cub->indic2 = 0;
	cub->indic3 = 0;
	cub->data.img = NULL;
	cub->texture[0].img = NULL;
	cub->texture[1].img = NULL;
	cub->texture[2].img = NULL;
	cub->texture[3].img = NULL;
	cub->texture[4].img = NULL;
	cub->data.mlx_win = NULL;
	cub->map = NULL;
	cub->s.order = NULL;
	cub->s.dist = NULL;
	cub->s.zbuffer = NULL;
	cub->sxy = NULL;
}

void	ft_init_dir(t_cub *cub)
{
	if (cub->depart == 'N')
		cub->ray.dirx = -1;
	if (cub->depart == 'S')
		cub->ray.dirx = 1;
	if (cub->depart == 'E')
		cub->ray.diry = 1;
	if (cub->depart == 'W')
		cub->ray.diry = -1;
	if (cub->depart == 'N')
		cub->ray.plany = 0.66;
	if (cub->depart == 'S')
		cub->ray.plany = -0.66;
	if (cub->depart == 'E')
		cub->ray.planx = 0.66;
	if (cub->depart == 'W')
		cub->ray.planx = -0.66;
}

void	ft_init_ray(t_cub *cub)
{
	if (cub->ray.raydiry == 0)
		cub->ray.deltadistx = 0;
	else if (cub->ray.raydirx == 0)
		cub->ray.deltadistx = 1;
	else
		cub->ray.deltadistx = sqrt(1 + (cub->ray.raydiry
			* cub->ray.raydiry) / (cub->ray.raydirx *
			cub->ray.raydirx));
	if (cub->ray.raydirx == 0)
		cub->ray.deltadisty = 0;
	else if (cub->ray.raydiry == 0)
		cub->ray.deltadisty = 1;
	else
		cub->ray.deltadisty = sqrt(1 + (cub->ray.raydirx *
			cub->ray.raydirx) / (cub->ray.raydiry *
			cub->ray.raydiry));
}

void	ft_atoi3_check(const char *str, t_cub *cub)
{
	int i;
	int j;

	i = 0;
	j = 0;
	while (str[i] != ',')
		i++;
	if (str[i] == ',')
		j = 1;
	i++;
	while (str[i] == ' ')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
		i++;
	while ((str[i] < '0' || str[i] > '9') && str[i])
	{
		if (str[i] == ',')
			j++;
		i++;
	}
	if (j != 2)
		cub->err = 2;
	if (ft_nb_comma(str) != 2)
		cub->err = 2;
}

int		ft_emptyline(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '\t' && str[i] != ' ' && str[i] != '\0' &&
				str[i] != '\n' && str[i] != '\r' && str[i] != '\v'
				&& str[i] != '\f')
			return (1);
		i++;
	}
	return (0);
}
