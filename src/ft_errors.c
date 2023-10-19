/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_errors.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: k10nn <k10nn@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:17 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/18 22:53:46 by k10nn            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_error(t_cub *cub, char *str)
{
	int	i;

	i = -1;
	cub->indic3 = 1;
	//write(1, "Error\n", 6);
	write(1, str, ft_strlen(str));
	if (cub->no)
		free(cub->no);
	if (cub->so)
		free(cub->so);
	if (cub->we)
		free(cub->we);
	if (cub->ea)
		free(cub->ea);
	if (cub->sp)
		free(cub->sp);
	if (cub->map)
	{
		while (++i < cub->nblines)
			free(cub->map[i]);
	}
	ft_error2(cub);
}

void	ft_error2(t_cub *cub)
{
	if (cub->map)
		free(cub->map);
	if (cub->s.order)
		free(cub->s.order);
	if (cub->s.dist)
		free(cub->s.dist);
	if (cub->sxy)
		free(cub->sxy);
	if (cub->s.zbuffer)
		free(cub->s.zbuffer);
	ft_exit(cub);
}

void	ft_verify_errors(t_cub *cub)
{
	if (ft_walls(cub) == 1)
		ft_error(cub, "Error!\nMap not surrounded by 1\n");
	if (cub->depart == 'x')
		ft_error(cub, "Error!\nNo player\n");
	if (cub->indic2 != 6)
		ft_error(cub, "Error!\nWrong F or C character\n");
	if (cub->multiplayer == 1)
		ft_error(cub, "Error!\nMore than one player\n");
	if (cub->blankline == 1)
		ft_error(cub, "Error!\nEmpty line in the map\n");
	if (cub->errcharmap == 2)
		ft_error(cub, "Error!\nInvalid character in the map\n");
}

int	ft_exit(t_cub *cub)
{
	if (cub->indic3 == 0)
		ft_error(cub, "Success!\n");
	if (cub->data.img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->data.img);
	if (cub->data.img2)
		mlx_destroy_image(cub->data.mlx_ptr, cub->data.img2);
	if (cub->texture[DIR_SO].img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->texture[DIR_SO].img);
	if (cub->texture[DIR_NO].img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->texture[DIR_NO].img);
	if (cub->texture[DIR_EA].img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->texture[DIR_EA].img);
	if (cub->texture[DIR_WE].img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->texture[DIR_WE].img);
	if (cub->texture[DIR_SP].img)
		mlx_destroy_image(cub->data.mlx_ptr, cub->texture[DIR_SP].img);
	if (cub->data.mlx_win)
		mlx_destroy_window(cub->data.mlx_ptr, cub->data.mlx_win);
	if (cub->data.mlx_ptr)
	{
		mlx_destroy_display(cub->data.mlx_ptr);
		free(cub->data.mlx_ptr);
	}
	exit(0);
}
