/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:17 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:08:18 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int		ft_strlen_dot(char *str)
{
	int j;
	int i;

	j = 0;
	i = 0;
	while (str[i] != '.')
		i++;
	while (str[i] != '\0')
	{
		i++;
		j++;
	}
	return (j);
}

int		ft_charinstr(char *str, char c)
{
	int i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int		ft_depart(char c, t_cub *cub, int i, int j)
{
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		if (cub->depart != 'x')
			cub->multiplayer = 1;
		cub->depart = c;
		cub->dx = i;
		cub->dy = j;
		return (1);
	}
	return (0);
}

int		ft_walls_util(char *str)
{
	int i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] != '1')
			return (1);
		i++;
	}
	return (0);
}

void	ft_swap(t_cub *cub)
{
	void *tmp;

	tmp = cub->data.img;
	cub->data.img = cub->data.img2;
	cub->data.img2 = tmp;
	tmp = cub->data.addr;
	cub->data.addr = cub->data.addr2;
	cub->data.addr2 = tmp;
}
