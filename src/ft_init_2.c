/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: k10nn <k10nn@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:53 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/18 22:13:25 by k10nn            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_init_ray(t_cub *cub)
{
	if (cub->ray.raydiry == 0)
		cub->ray.deltadistx = 0;
	else if (cub->ray.raydirx == 0)
		cub->ray.deltadistx = 1;
	else
		cub->ray.deltadistx = sqrt(1 + (cub->ray.raydiry \
			* cub->ray.raydiry) / (cub->ray.raydirx \
			* cub->ray.raydirx));
	if (cub->ray.raydirx == 0)
		cub->ray.deltadisty = 0;
	else if (cub->ray.raydiry == 0)
		cub->ray.deltadisty = 1;
	else
		cub->ray.deltadisty = sqrt(1 + (cub->ray.raydirx \
			* cub->ray.raydirx) / (cub->ray.raydiry \
			* cub->ray.raydiry));
}

void	ft_init_ray2(t_cub *cub)
{
	cub->s.zbuffer = (double *)malloc(sizeof(double) * cub->rx);
	if (!cub->s.zbuffer)
		exit(0);
	cub->data.forward = 0;
	cub->data.back = 0;
	cub->data.left = 0;
	cub->data.right = 0;
	cub->data.rotate_right = 0;
	cub->data.rotate_left = 0;
	cub->ray.posx = (double)cub->dx + 0.5;
	cub->ray.posy = (double)cub->dy + 0.5;
	cub->ray.dirx = 0;
	cub->ray.diry = 0;
	cub->ray.planx = 0;
	cub->ray.plany = 0;
	ft_init_dir(cub);
}

void	ft_init_ray3(t_cub *cub)
{
	cub->ray.hit = 0;
	cub->ray.perwalldist = 0;
	cub->ray.camerax = 2 * cub->ray.x / (double)cub->rx - 1;
	cub->ray.raydirx = cub->ray.dirx + cub->ray.planx * \
						cub->ray.camerax;
	cub->ray.raydiry = cub->ray.diry + cub->ray.plany * \
						cub->ray.camerax;
	cub->ray.mapx = (int)cub->ray.posx;
	cub->ray.mapy = (int)cub->ray.posy;
	cub->ray.movespeed = 0.04;
	cub->ray.rotspeed = 0.033 * 1.8;
	ft_init_ray(cub);
}

void	ft_init_texture(t_cub *cub)
{
	if (cub->ray.side == 0 && cub->ray.raydirx < 0)
		cub->t.texdir = DIR_SO;
	if (cub->ray.side == 0 && cub->ray.raydirx >= 0)
		cub->t.texdir = DIR_NO;
	if (cub->ray.side == 1 && cub->ray.raydiry < 0)
		cub->t.texdir = DIR_EA;
	if (cub->ray.side == 1 && cub->ray.raydiry >= 0)
		cub->t.texdir = DIR_WE;
	if (cub->ray.side == 0)
		cub->t.wallx = cub->ray.posy + cub->ray.perwalldist \
						* cub->ray.raydiry;
	else
		cub->t.wallx = cub->ray.posx + cub->ray.perwalldist \
						* cub->ray.raydirx;
	cub->t.wallx -= floor((cub->t.wallx));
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
