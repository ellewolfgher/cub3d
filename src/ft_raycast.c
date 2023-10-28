/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_raycast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:12 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/27 22:43:57 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_raycasting(t_cub *cub)
{
	cub->ray.x = 0;
	while (cub->ray.x < cub->rx)
	{
		ft_init_ray3(cub);
		ft_stepsidedist(cub);
		ft_color_column(cub);
		cub->s.zbuffer[cub->ray.x] = cub->ray.perwalldist;
		cub->ray.x++;
	}
	ft_sprite(cub);
	if (cub->save == 1)
		ft_save(cub);
	mlx_put_image_to_window(cub->data.mlx_ptr, cub->data.mlx_win, \
		cub->data.img, 0, 0);
	ft_forward_back(cub);
	ft_left_right(cub);
	ft_rotate_right_left(cub);
	ft_swap(cub);
	return (0);
}

void	ft_get_texture(t_cub *cub)
{
	ft_xpm_to_texture(cub->no, DIR_NO, cub);
	ft_xpm_to_texture(cub->so, DIR_SO, cub);
	ft_xpm_to_texture(cub->we, DIR_WE, cub);
	ft_xpm_to_texture(cub->ea, DIR_EA, cub);
	ft_xpm_to_texture(cub->sp, DIR_SP, cub);
}

void	ft_xpm_to_texture(char *filename, int texture_id, t_cub *cub)
{
	cub->texture[texture_id].img = mlx_xpm_file_to_image(
			cub->data.mlx_ptr,
			filename,
			&(cub->texture[texture_id].width),
			&(cub->texture[texture_id].height)
			);
	if (!cub->texture[texture_id].img)
		ft_error(cub, "Loading texture\n");
	cub->texture[texture_id].addr = (int *)mlx_get_data_addr(
			cub->texture[texture_id].img,
			&cub->texture[texture_id].bits_per_pixel,
			&cub->texture[texture_id].line_length,
			&cub->texture[texture_id].endian
			);
}

void	ft_draw_texture(t_cub *cub, int x, int y)
{
	y = cub->ray.drawstart - 1;
	ft_init_texture(cub);
	cub->t.step = 1.0 * cub->texture[DIR_NO].height / cub->ray.lineheight;
	cub->t.texx = (int)(cub->t.wallx \
		* (double)cub->texture[cub->t.texdir].width);
	if (cub->ray.side == 0 && cub->ray.raydirx > 0)
		cub->t.texx = cub->texture[cub->t.texdir].width \
		- cub->t.texx - 1;
	if (cub->ray.side == 1 && cub->ray.raydiry < 0)
		cub->t.texx = cub->texture[cub->t.texdir].width \
		- cub->t.texx - 1;
	cub->t.texpos = (cub->ray.drawstart - cub->ry / 2 \
		+ cub->ray.lineheight / 2) * cub->t.step;
	while (++y <= cub->ray.drawend)
	{
		cub->t.texy = (int)cub->t.texpos \
			& (cub->texture[cub->t.texdir].height - 1);
		cub->t.texpos += cub->t.step;
		if (y < cub->ry && x < cub->rx)
			cub->data.addr[y * cub->data.line_length / 4 + x] \
				= cub->texture[cub->t.texdir].addr[cub->t.texy \
				* cub->texture[cub->t.texdir].line_length \
				/ 4 + cub->t.texx];
	}
}
