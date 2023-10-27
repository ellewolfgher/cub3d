/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_keys.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: k10nn <k10nn@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:58 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/27 20:34:24 by k10nn            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_key_press(int keycode, t_cub *cub)
{
	if (keycode == FORWARD_W)
		cub->data.forward = 1;
	else if (keycode == BACK_S)
		cub->data.back = 1;
	else if (keycode == LEFT_A)
		cub->data.left = 1;
	else if (keycode == RIGHT_D)
		cub->data.right = 1;
	else if (keycode == ROTATE_LEFT)
		cub->data.rotate_left = 1;
	else if (keycode == ROTATE_RIGHT)
		cub->data.rotate_right = 1;
	else if (keycode == 65307)
		ft_error(cub, "Well Done! Success!\n");
	return (1);
}

int	ft_key_release(int keycode, t_cub *cub)
{
	if (keycode == FORWARD_W)
		cub->data.forward = 0;
	else if (keycode == BACK_S)
		cub->data.back = 0;
	else if (keycode == LEFT_A)
		cub->data.left = 0;
	else if (keycode == RIGHT_D)
		cub->data.right = 0;
	else if (keycode == ROTATE_LEFT)
		cub->data.rotate_left = 0;
	else if (keycode == ROTATE_RIGHT)
		cub->data.rotate_right = 0;
	return (1);
}
