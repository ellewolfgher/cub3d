/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:00 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:33:30 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_parse_map(char *file, t_cub *cub)
{
	int			fd;
	int			ret;
	char		*str;

	ret = 1;
	str = NULL;
	fd = open(file, O_RDONLY);
	if (!(cub->map = malloc(sizeof(char*) * cub->nblines))) //Normi: Assignment in control structure
		return (0);
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (cub->insidemap == 1 && ft_emptyline(str) == 0 \
				&& cub->count < cub->nblines)
			cub->blankline = 1;
		if ((cub->insidemap = ft_valid_map(str, cub)) == 1) //Normi: Assignment in control structure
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

void	ft_map(char *str, t_cub *cub)
{
	int			i;
	static int	snblines = 0;
	static int	ssizeline = 0;

	i = 0;
	if (ft_valid_map(str, cub) == 1)
	{
		if (cub->f == -1 || cub->c == -1 || cub->no == NULL \
				|| cub->so == NULL || cub->we == NULL \
				|| cub->ea == NULL || cub->sp == NULL)
			cub->err = 2;
		if ((i = ft_strlen(str)) > ssizeline) //Normi: Assignment in control structure
			ssizeline = i;
		snblines = snblines + 1;
	}
	cub->nblines = snblines;
	cub->sizeline = ssizeline;
}

int	ft_valid_map(char *str, t_cub *cub)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	if (ft_charinstr(str, '1') == 1 || ft_charinstr(str, '0') == 1)
	{
		while (str[i] != '\0')
		{
			if (str[i] != ' ' && str[i] != '0' && str[i] != '1' \
					&& str[i] != '2' && str[i] != 'N' && str[i] != 'S' \
					&& str[i] != 'E' && str[i] != 'W' && str[i] != '\n' \
					&& str[i] != '\t')
			{
				if (cub->insidemap == 1)
					cub->errcharmap = 2;
				return (0);
			}
			i++;
		}
		return (1);
	}
	return (0);
}

int	ft_copy_map(char *str, t_cub *cub)
{
	static int	i = 0;
	int			j;

	j = 0;
	cub->map[i] = NULL;
	if (!(cub->map[i] = malloc(sizeof(char) * cub->sizeline + 1))) //Normi: Assignment in control structure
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
