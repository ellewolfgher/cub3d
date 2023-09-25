/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:03 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:31:54 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_parsing(char *file, t_cub *cub)
{
	int			fd;
	int			ret;
	char		*str;

	ret = 1;
	str = NULL;
	if ((fd = open(file, O_DIRECTORY)) != -1) //identifier "O_DIRECTORY" is undefined
		ft_error(cub, "Invalid: is a directory\n");
	if ((fd = open(file, O_RDONLY)) == -1) //Normi: Assignment in control structure
		ft_error(cub, "Invalid .cub file\n");
	cub->err = 0;
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (cub->err == 2)
			ft_error(cub, "Parsing error detected\n");
		ft_color_resolution(&str, cub);
		ft_texture(str, cub);
		ft_map(str, cub);
		free(str);
	}
	close(fd);
	if (cub->sizeline == 0 || cub->nblines == 0)
		ft_error(cub, "Map missing\n");
	ft_parse_map(file, cub);
}

int	ft_walls(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < cub->nblines)
	{
		if (cub->map[i][0] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (i < cub->nblines)
	{
		if (cub->map[i][cub->sizeline - 1] != '1')
			return (1);
		i++;
	}
	if (ft_walls_util(cub->map[0]) == 1)
		return (1);
	if (ft_walls_util(cub->map[cub->nblines - 1]) == 1)
		return (1);
	return (0);
}

void	ft_texture(char *str, t_cub *cub)
{
	int			i;
	static int	j = 0;

	i = 0;
	if (str[i] == 'S' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->no, cub, 2);
	else if (str[i] == 'N' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->so, cub, 2);
	else if (str[i] == 'E' && str[i + 1] == 'A')
		ft_path_texture(str, &cub->we, cub, 2);
	else if (str[i] == 'W' && str[i + 1] == 'E')
		ft_path_texture(str, &cub->ea, cub, 2);
	else if (str[i] == 'S' && str[i + 1] != 'O')
		ft_path_texture(str, &cub->sp, cub, 1);
	else if (str[0] != 'N' && str[0] != 'S' && str[0] != 'W' && str[0] != 'E' \
			&& str[0] != 'R' && str[0] != 'F' && str[0] != 'C' \
			&& str[0] > 65 && str[0] < 122)
		cub->err = 2;
	j++;
}

int	ft_path_texture(char *str, char **text, t_cub *cub, int j)
{
	cub->count2 = 0;
	if (*text != NULL)
	{
		cub->err = 2;
		return (0);
	}
	if (ft_charinstr(str, '.') == 0 || ft_charinstr(str, '/') == 0 \
			|| ft_strlen_dot(str) <= 2)
		cub->err = 2;
	while (str[j] != '.')
	{
		if (str[j] != ' ' && str[j] != '.')
			cub->err = 2;
		j++;
	}
	if (!(*text = (char *)(malloc(sizeof(char) * (ft_strlen_dot(str) + 1))))) //Normi: Assignment in control structure
		cub->err = 2;
	while (str[j] != '\0')
	{
		(*text)[cub->count2] = str[j];
		cub->count2++;
		j++;
	}
	(*text)[cub->count2] = '\0';
	return (0);
}

void	ft_color_resolution(char **str, t_cub *cub)
{
	int			i;

	i = 0;
	cub->i = 1;
	if (cub->sizeline > 0 && (cub->no == NULL || cub->so == NULL \
			|| cub->we == NULL || cub->ea == NULL || cub->sp == NULL))
		cub->err = 2;
	if ((cub->no != NULL || cub->so != NULL || cub->we != NULL \
			|| cub->ea != NULL || cub->sp != NULL) && (cub->rx == 0 \
			|| cub->ry == 0))
		cub->err = 2;
	if (*str[i] == 'R')
	{
		if (cub->rx != 0 && cub->ry != 0)
			cub->err = 2;
		cub->rx = ft_atoi2(*str, cub);
		cub->ry = ft_atoi2(*str, cub);
		if (ft_atoi2(*str, cub) > 0 || cub->rx == 0 || cub->ry == 0)
			cub->err = 2;
	}
	else if (*str[i] == 'F')
		cub->f = ft_atoi3(*str, cub);
	else if (*str[i] == 'C')
		cub->c = ft_atoi3(*str, cub);
}
