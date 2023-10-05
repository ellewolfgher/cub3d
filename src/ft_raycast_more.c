/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_raycast_more.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:05 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/03 21:49:03 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_stepsidedist(t_cub *cub)
{
	if (cub->ray.raydirx < 0)
	{
		cub->ray.stepx = -1;
		cub->ray.sidedistx = (cub->ray.posx - cub->ray.mapx) \
							* cub->ray.deltadistx;
	}
	else
	{
		cub->ray.stepx = 1;
		cub->ray.sidedistx = (cub->ray.mapx + 1.0 - cub->ray.posx) \
							* cub->ray.deltadistx;
	}
	if (cub->ray.raydiry < 0)
	{
		cub->ray.stepy = -1;
		cub->ray.sidedisty = (cub->ray.posy - cub->ray.mapy) \
							* cub->ray.deltadisty;
	}
	else
	{
		cub->ray.stepy = 1;
		cub->ray.sidedisty = (cub->ray.mapy + 1.0 - cub->ray.posy) \
							* cub->ray.deltadisty;
	}
	ft_ippray(cub);
}

void	ft_ippray(t_cub *cub)
{
	while (cub->ray.hit == 0)
	{
		if (cub->ray.sidedistx < cub->ray.sidedisty)
		{
			cub->ray.sidedistx += cub->ray.deltadistx;
			cub->ray.mapx += cub->ray.stepx;
			cub->ray.side = 0;
		}
		else
		{
			cub->ray.sidedisty += cub->ray.deltadisty;
			cub->ray.mapy += cub->ray.stepy;
			cub->ray.side = 1;
		}
		if (cub->map[cub->ray.mapx][cub->ray.mapy] == '1')
			cub->ray.hit = 1;
	}
	ft_drawstartend(cub);
}

void	ft_drawstartend(t_cub *cub)
{
	if (cub->ray.side == 0)
		cub->ray.perwalldist = ((double)cub->ray.mapx \
			- cub->ray.posx + (1 - (double)cub->ray.stepx) \
				/ 2) / cub->ray.raydirx;
	else
		cub->ray.perwalldist = ((double)cub->ray.mapy \
			- cub->ray.posy + (1 - (double)cub->ray.stepy) \
				/ 2) / cub->ray.raydiry;
	cub->ray.lineheight = (int)(cub->ry / cub->ray.perwalldist);
	cub->ray.drawstart = -cub->ray.lineheight / 2 + cub->ry / 2;
	if (cub->ray.drawstart < 0)
		cub->ray.drawstart = 0;
	if (cub->ray.drawstart > cub->ry)
		cub->ray.drawstart = cub->ry;
	cub->ray.drawend = cub->ray.lineheight / 2 + cub->ry / 2;
	if (cub->ray.drawend >= cub->ry || cub->ray.drawend < 0)
		cub->ray.drawend = cub->ry - 1;
}

int	ft_color_column(t_cub *cub)
{
	int	j;
	int	i;

	j = -1;
	cub->ray.drawend = cub->ry - cub->ray.drawstart;
	i = cub->ray.drawend;
	while (++j < cub->ray.drawstart)
		cub->data.addr[j * cub->data.line_length / 4 \
			+ cub->ray.x] = cub->c;
	if (j <= cub->ray.drawend)
		ft_draw_texture(cub, cub->ray.x, j);
	j = i;
	while (++j < cub->ry)
		cub->data.addr[j * cub->data.line_length / 4 \
			+ cub->ray.x] = cub->f;
	return (0);
}
