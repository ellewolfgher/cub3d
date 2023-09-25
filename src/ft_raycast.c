/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_raycast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:12 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:24:20 by ewolfghe         ###   ########.fr       */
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
	if (!(cub->texture[0].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->no, &(cub->texture[0].width), \
			&(cub->texture[0].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture SO\n");
	if (!(cub->texture[1].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->so, &(cub->texture[1].width), \
			&(cub->texture[1].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture NO\n");
	if (!(cub->texture[2].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->we, &(cub->texture[2].width), \
			&(cub->texture[2].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture EA\n");
	if (!(cub->texture[3].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->ea, &(cub->texture[3].width), \
			&(cub->texture[3].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture WE\n");
	if (!(cub->texture[4].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->sp, &(cub->texture[4].width), \
			&(cub->texture[4].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture S\n");
	ft_get_texture_adress(cub);
}

void	ft_get_texture_adress(t_cub *cub)
{
	cub->texture[0].addr = (int *)mlx_get_data_addr(cub->texture[0].img,
			&cub->texture[0].bits_per_pixel,
			&cub->texture[0].line_length, &cub->texture[0].endian);
	cub->texture[1].addr = (int *)mlx_get_data_addr(cub->texture[1].img,
			&cub->texture[1].bits_per_pixel,
			&cub->texture[1].line_length, &cub->texture[1].endian);
	cub->texture[2].addr = (int *)mlx_get_data_addr(cub->texture[2].img,
			&cub->texture[2].bits_per_pixel,
			&cub->texture[2].line_length, &cub->texture[2].endian);
	cub->texture[3].addr = (int *)mlx_get_data_addr(cub->texture[3].img,
			&cub->texture[3].bits_per_pixel,
			&cub->texture[3].line_length, &cub->texture[3].endian);
	cub->texture[4].addr = (int *)mlx_get_data_addr(cub->texture[4].img,
			&cub->texture[4].bits_per_pixel,
			&cub->texture[4].line_length, &cub->texture[4].endian);
}

void	ft_draw_texture(t_cub *cub, int x, int y)
{
	y = cub->ray.drawstart - 1;
	ft_init_texture(cub);
	cub->t.step = 1.0 * cub->texture[0].height / cub->ray.lineheight;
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
