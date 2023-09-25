/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:55 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:34:07 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_init(t_cub *cub)
{
	cub->no = NULL;
	cub->so = NULL;
	cub->we = NULL;
	cub->ea = NULL;
	cub->sp = NULL;
	cub->map = NULL;
	cub->f = -1;
	cub->c = -1;
	cub->rx = 0;
	cub->ry = 0;
	cub->dx = 0;
	cub->dy = 0;
	cub->sum = 0;
	cub->count = 0;
	cub->nblines = 0;
	cub->sizeline = 0;
	cub->insidemap = 0;
	cub->blankline = 0;
	cub->errcharmap = 0;
	cub->multiplayer = 0;
	ft_init_map(cub);
}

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

void	ft_init_sprite(t_cub *cub)
{
	int	i;
	int	j;

	i = -1;
	cub->s.nbspr = 0;
	ft_verify_errors(cub);
	while (++i < cub->nblines)
	{
		j = -1;
		while (++j < cub->sizeline)
		{
			if (cub->map[i][j] == '2')
				cub->s.nbspr += 1;
		}
	}
	if (!(cub->sxy = (t_sprxy *)malloc(sizeof(t_sprxy) * cub->s.nbspr))) //Normi: Assignment in control structure
		ft_error(cub, "Malloc sxy*");
	if (!(cub->s.order = (int *)malloc(sizeof(int) * cub->s.nbspr))) //Normi: Assignment in control structure
		ft_error(cub, "Malloc s.order*");
	if (!(cub->s.dist = (double *)malloc(sizeof(double) * cub->s.nbspr))) //Normi: Assignment in control structure
		ft_error(cub, "Malloc s.dist*");
	ft_init_sprite2(cub, 0, 0, 0);
	ft_mlx(cub);
}

void	ft_init_sprite2(t_cub *cub, int i, int j, int k)
{
	i = i - 1;
	while (++i < cub->nblines)
	{
		j = -1;
		while (++j < cub->sizeline)
		{
			if (cub->map[i][j] == '2')
			{
				cub->sxy[k].x = (double)i + 0.5;
				cub->sxy[k].y = (double)j + 0.5;
				k++;
			}
		}
	}
}
