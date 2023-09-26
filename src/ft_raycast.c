/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_raycast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:12 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 20:59:34 by kmatos-s         ###   ########.fr       */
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
	if (!(cub->texture[DIR_SO].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->no, &(cub->texture[DIR_SO].width), \
			&(cub->texture[DIR_SO].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture SO\n");
	if (!(cub->texture[DIR_NO].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->so, &(cub->texture[DIR_NO].width), \
			&(cub->texture[DIR_NO].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture NO\n");
	if (!(cub->texture[DIR_EA].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->we, &(cub->texture[DIR_EA].width), \
			&(cub->texture[DIR_EA].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture EA\n");
	if (!(cub->texture[DIR_WE].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->ea, &(cub->texture[DIR_WE].width), \
			&(cub->texture[DIR_WE].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture WE\n");
	if (!(cub->texture[DIR_SP].img = mlx_xpm_file_to_image(cub->data.mlx_ptr, \
			cub->sp, &(cub->texture[DIR_SP].width), \
			&(cub->texture[DIR_SP].height)))) //Normi: Assignment in control structure
		ft_error(cub, "Texture S\n");
	ft_get_texture_adress(cub);
}

void	ft_get_texture_adress(t_cub *cub)
{
	cub->texture[DIR_SO].addr = (int *)mlx_get_data_addr(cub->texture[DIR_SO].img,
			&cub->texture[DIR_SO].bits_per_pixel,
			&cub->texture[DIR_SO].line_length, &cub->texture[DIR_SO].endian);
	cub->texture[DIR_NO].addr = (int *)mlx_get_data_addr(cub->texture[DIR_NO].img,
			&cub->texture[DIR_NO].bits_per_pixel,
			&cub->texture[DIR_NO].line_length, &cub->texture[DIR_NO].endian);
	cub->texture[DIR_EA].addr = (int *)mlx_get_data_addr(cub->texture[DIR_EA].img,
			&cub->texture[DIR_EA].bits_per_pixel,
			&cub->texture[DIR_EA].line_length, &cub->texture[DIR_EA].endian);
	cub->texture[DIR_WE].addr = (int *)mlx_get_data_addr(cub->texture[DIR_WE].img,
			&cub->texture[DIR_WE].bits_per_pixel,
			&cub->texture[DIR_WE].line_length, &cub->texture[DIR_WE].endian);
	cub->texture[DIR_SP].addr = (int *)mlx_get_data_addr(cub->texture[DIR_SP].img,
			&cub->texture[DIR_SP].bits_per_pixel,
			&cub->texture[DIR_SP].line_length, &cub->texture[DIR_SP].endian);
}

void	ft_draw_texture(t_cub *cub, int x, int y)
{
	y = cub->ray.drawstart - 1;
	ft_init_texture(cub);
	cub->t.step = 1.0 * cub->texture[DIR_SO].height / cub->ray.lineheight;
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
