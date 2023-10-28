/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:55 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/27 22:41:19 by kmatos-s         ###   ########.fr       */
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
	cub->data.mlx_ptr = NULL;
	cub->f = -1;
	cub->c = -1;
	cub->rx = WINDOW_WIDTH;
	cub->ry = WINDOW_HEIGHT;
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
	cub->exit_code = 0;
	ft_init_map(cub);
}

void	ft_init_map(t_cub *cub)
{
	cub->depart = 'x';
	cub->indic2 = 0;
	cub->indic3 = 0;
	cub->data.img = NULL;
	cub->data.img2 = NULL;
	cub->texture[DIR_NO].img = NULL;
	cub->texture[DIR_SO].img = NULL;
	cub->texture[DIR_WE].img = NULL;
	cub->texture[DIR_EA].img = NULL;
	cub->texture[DIR_SP].img = NULL;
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
			if (cub->map[i][j] == '2')
				cub->s.nbspr += 1;
	}
	ft_init_sprite_allocations(cub);
	ft_init_sprite2(cub, 0, 0, 0);
	ft_mlx(cub);
}

void	ft_init_sprite_allocations(t_cub *cub)
{
	cub->sxy = (t_sprxy *)malloc(sizeof(t_sprxy) * cub->s.nbspr);
	if (!cub->sxy)
		ft_error(cub, "Error!\nMalloc sxy*");
	cub->s.order = (int *)malloc(sizeof(int) * cub->s.nbspr);
	if (!cub->s.order)
		ft_error(cub, "Error!\nMalloc s.order*");
	cub->s.dist = (double *)malloc(sizeof(double) * cub->s.nbspr);
	if (!cub->s.dist)
		ft_error(cub, "Error!\nMalloc s.dist*");
}

// comment: OLD VERSION TO COMPARE IF ERROR
// void	ft_init_sprite(t_cub *cub) //25 lines
// {
// 	int	i;
// 	int	j;

// 	i = -1;
// 	cub->s.nbspr = 0;
// 	ft_verify_errors(cub);
// 	while (++i < cub->nblines)
// 	{
// 		j = -1;
// 		while (++j < cub->sizeline)
// 		{
// 			if (cub->map[i][j] == '2')
// 				cub->s.nbspr += 1;
// 		}
// 	}
// 	cub->sxy = (t_sprxy *)malloc(sizeof(t_sprxy) * cub->s.nbspr);
// 	if (!cub->sxy)
// 		ft_error(cub, "Malloc sxy*");
// 	cub->s.order = (int *)malloc(sizeof(int) * cub->s.nbspr);
// 	if (!cub->s.order)
// 		ft_error(cub, "Malloc s.order*");
// 	cub->s.dist = (double *)malloc(sizeof(double) * cub->s.nbspr);
// 	if (!cub->s.dist)
// 		ft_error(cub, "Malloc s.dist*");
// 	ft_init_sprite2(cub, 0, 0, 0);
// 	ft_mlx(cub);
// }
