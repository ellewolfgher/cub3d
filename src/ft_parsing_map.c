/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:00 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/28 20:17:52 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_parse_map(char *file_content, t_cub *cub)
{
	int		i;
	char	**lines;

	cub->map = ft_calloc(sizeof(char *), cub->nblines);
	if (!cub->map)
		return (0);
	i = 0;
	lines = ft_split(file_content, '\n');
	while (lines[i])
	{
		if (!ft_is_map_start(lines[i]))
		{
			cub->count++;
			ft_copy_map(lines[i], cub);
		}
		free(lines[i]);
		i++;
	}
	free(lines);
	free(file_content);
	ft_init_sprite(cub);
	return (0);
}

int	ft_copy_map(char *str, t_cub *cub)
{
	static int	i = 0;
	int			j;

	j = 0;
	cub->map[i] = malloc(sizeof(char) * cub->sizeline + 1);
	if (!cub->map[i])
		return (0);
	while (str[j] != '\0')
	{
		if (ft_depart(str[j], cub, i, j) == 1)
			cub->map[i][j] = '0';
		else if (str[j] == ' ')
			cub->map[i][j] = '1';
		else
			cub->map[i][j] = str[j];
		j++;
	}
	while (j <= (cub->sizeline - 1))
	{
		cub->map[i][j] = '1';
		j++;
	}
	cub->map[i][j] = '\0';
	i++;
	return (0);
}
