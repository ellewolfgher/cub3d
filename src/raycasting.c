#include "../inc/cub3d.h"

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

void	ft_get_texture(t_cub *cub)
{
	if (!(cub->texture[0].img = mlx_xpm_file_to_image(cub->data.mlx_ptr,
					cub->no, &(cub->texture[0].width),
					&(cub->texture[0].height))))
		ft_error(cub, "Texture SO\n");
	if (!(cub->texture[1].img = mlx_xpm_file_to_image(cub->data.mlx_ptr,
					cub->so, &(cub->texture[1].width),
					&(cub->texture[1].height))))
		ft_error(cub, "Texture NO\n");
	if (!(cub->texture[2].img = mlx_xpm_file_to_image(cub->data.mlx_ptr,
					cub->we, &(cub->texture[2].width),
					&(cub->texture[2].height))))
		ft_error(cub, "Texture EA\n");
	if (!(cub->texture[3].img = mlx_xpm_file_to_image(cub->data.mlx_ptr,
					cub->ea, &(cub->texture[3].width),
					&(cub->texture[3].height))))
		ft_error(cub, "Texture WE\n");
	if (!(cub->texture[4].img = mlx_xpm_file_to_image(cub->data.mlx_ptr,
					cub->sp, &(cub->texture[4].width),
					&(cub->texture[4].height))))
		ft_error(cub, "Texture S\n");
	ft_get_texture_adress(cub);
}

int		ft_raycasting(t_cub *cub)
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
	mlx_put_image_to_window(cub->data.mlx_ptr, cub->data.mlx_win,
			cub->data.img, 0, 0);
	ft_forward_back(cub);
	ft_left_right(cub);
	ft_rotate_right_left(cub);
	ft_swap(cub);
	return (0);
}

int		ft_mlx(t_cub *cub)
{
	ft_init_ray2(cub);
	if (!(cub->data.mlx_ptr = mlx_init()))
		ft_error(cub, "Mlx init impossible\n");
	mlx_get_screen_size(cub->data.mlx_ptr, &cub->screenx, &cub->screeny);
	cub->rx = (cub->rx > cub->screenx) ? cub->screenx : cub->rx;
	cub->ry = (cub->ry > cub->screeny) ? cub->screeny : cub->ry;
	ft_get_texture(cub);
	cub->data.img = mlx_new_image(cub->data.mlx_ptr, cub->rx, cub->ry);
	cub->data.addr = (int *)mlx_get_data_addr(cub->data.img, &cub->data.
			bits_per_pixel, &cub->data.line_length, &cub->data.endian);
	if (cub->save == 1)
		ft_raycasting(cub);
	cub->data.mlx_win = mlx_new_window(cub->data.mlx_ptr, cub->rx,
			cub->ry, "Cub3D!");
	cub->data.img2 = mlx_new_image(cub->data.mlx_ptr, cub->rx, cub->ry);
	cub->data.addr2 = (int *)mlx_get_data_addr(cub->data.img2, &cub->
			data.bits_per_pixel, &cub->data.line_length, &cub->data.endian);
	mlx_hook(cub->data.mlx_win, 33, 1L << 17, ft_exit, cub);
	mlx_hook(cub->data.mlx_win, 2, 1L << 0, ft_key_press, cub);
	mlx_loop_hook(cub->data.mlx_ptr, ft_raycasting, cub);
	mlx_hook(cub->data.mlx_win, 3, 1L << 1, ft_key_release, cub);
	mlx_loop(cub->data.mlx_ptr);
	return (0);
}
