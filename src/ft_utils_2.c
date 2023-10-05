/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:17 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/27 20:44:26 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_strlen_dot(char *str)
{
	int	j;
	int	i;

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

int	ft_charinstr(char *str, char c)
{
	int	i;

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

int	ft_depart(char c, t_cub *cub, int i, int j)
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

int	ft_walls_util(char *str)
{
	int	i;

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
	void	*tmp;

	tmp = cub->data.img;
	cub->data.img = cub->data.img2;
	cub->data.img2 = tmp;
	tmp = cub->data.addr;
	cub->data.addr = cub->data.addr2;
	cub->data.addr2 = tmp;
}

int	ft_has_texture_paths(t_cub *cub)
{
	if (!cub->no || !cub->so || !cub->we || !cub->ea || !cub->sp)
	{
		cub->err = 2;
		return (0);
	}
	return (1);
}

int	ft_has_colors(t_cub *cub)
{
	if (cub->f == -1 || cub->err == 2 || cub->c == -1)
	{
		cub->err = 2;
		return (0);
	}
	return (1);
}
