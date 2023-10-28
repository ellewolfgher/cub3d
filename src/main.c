/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:25 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/28 20:07:50 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	main(int argc, char **argv)
{
	t_cub	cub;

	cub.save = 0;
	ft_init(&cub);
	if (argc == 2 || (argc == 3 && ft_check_save(argv[2]) == 1))
	{
		if (argc == 3)
			cub.save = 1;
		ft_cub(argv[1], &cub);
	}
	else
		write(1, "Error\nInvalid arguments\n", 25);
}

int	ft_cub(char *str, t_cub *cub)
{
	int			i;

	i = 0;
	while (str[i] != '\0')
		i++;
	while (str[i] != '.')
	{
		i--;
		if (i == 0)
		{
			ft_error(cub, "Error!\nInvalid map name\n");
			return (0);
		}
	}
	if (str[i + 1] == 'c' && str[i + 2] == 'u' && str[i + 3] == 'b')
		ft_parsing(str, cub);
	else
		ft_error(cub, "Error!\nInvalid map name\n");
	return (0);
}

void	ft_initialize_mlx(t_cub *cub)
{
	ft_init_ray2(cub);
	cub->data.mlx_ptr = mlx_init();
	if (!cub->data.mlx_ptr)
		ft_error(cub, "Error!\nMlx init impossible\n");
	mlx_get_screen_size(cub->data.mlx_ptr, &cub->screenx, &cub->screeny);
	if (cub->rx > cub->screenx)
		cub->rx = cub->screenx;
	if (cub->ry > cub->screeny)
		cub->ry = cub->screeny;
	ft_get_texture(cub);
	cub->data.img = mlx_new_image(cub->data.mlx_ptr, cub->rx, cub->ry);
	cub->data.addr = (int *)mlx_get_data_addr(cub->data.img, \
		&cub->data.bits_per_pixel, &cub->data.line_length, &cub->data.endian);
	if (cub->save == 1)
		ft_raycasting(cub);
	cub->data.mlx_win = mlx_new_window(cub->data.mlx_ptr, cub->rx,
			cub->ry, "Cub3D!");
	cub->data.img2 = mlx_new_image(cub->data.mlx_ptr, cub->rx, cub->ry);
	cub->data.addr2 = (int *)mlx_get_data_addr(cub->data.img2, \
		&cub->data.bits_per_pixel, &cub->data.line_length, &cub->data.endian);
}

int	ft_handle_events_and_loop(t_cub *cub)
{
	mlx_hook(cub->data.mlx_win, 17, 1L << 17, ft_exit, cub);
	mlx_hook(cub->data.mlx_win, 2, 1L << 0, ft_key_press, cub);
	mlx_loop_hook(cub->data.mlx_ptr, ft_raycasting, cub);
	mlx_hook(cub->data.mlx_win, 3, 1L << 1, ft_key_release, cub);
	mlx_loop(cub->data.mlx_ptr);
	return (0);
}

int	ft_mlx(t_cub *cub)
{
	ft_initialize_mlx(cub);
	return (ft_handle_events_and_loop(cub));
}
