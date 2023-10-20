/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:00 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/20 20:14:03 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_parse_map(char *file, t_cub *cub) //Normi: Too many lines
{
	int			fd;
	int			ret;
	char		*str;

	ret = 1;
	str = NULL;
	fd = open(file, O_RDONLY);
	cub->map = malloc(sizeof(char *) * cub->nblines);
	if (!cub->map)
		return (0);
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (!(str[0] != ' ' && str[0] != '\t' && str[0] != '1' && str[0] != '0'))
		{
			cub->count++;
			ft_copy_map(str, cub);
		}
		free(str);
	}
	close(fd);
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
