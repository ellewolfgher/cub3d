/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/19 20:43:15 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/28 18:34:09 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_is_map_space(char c)
{
	if (c == ' ' || c == '\t' || c == 0 || c == '\n')
		return (1);
	return (0);
}

char	ft_gchar(char *str, int index)
{
	int	len;

	if (index < 0 || !str)
		return (0);
	len = ft_strlen(str);
	if (index > len)
		return (str[len]);
	return (str[index]);
}

int	ft_is_map_start(char *str)
{
	if (str && str[0] != ' ' && str[0] != '1' && str[0] != '0')
		return (1);
	return (0);
}

char	*ft_parse_file(t_cub *cub, char *file_name)
{
	int		fd;
	char	*file_content;
	char	**lines;
	int		i;

	fd = open(file_name, O_DIRECTORY);
	if (fd != -1)
		ft_error(cub, "Error!\nInvalid: is a directory\n");
	fd = open(file_name, O_RDONLY);
	if (fd == -1)
		ft_error(cub, "Error!\nInvalid .cub file\n");
	file_content = read_file(fd);
	lines = ft_split_inclusive(file_content, '\n');
	cub->err = ft_map(lines, cub);
	i = 0;
	while (lines[i])
	{
		ft_color_resolution(lines[i], cub);
		ft_texture(lines[i], cub);
		free(lines[i]);
		i++;
	}
	free(lines);
	close(fd);
	return (file_content);
}

int	ft_is_map_broken(char **map_lines)
{
	int	i;
	int	j;

	i = 0;
	while (ft_is_map_start(map_lines[i]))
		i++;
	while (map_lines[i])
	{
		j = 0;
		while (map_lines[i] && map_lines[i][0] == '\n')
		{
			j++;
			i++;
		}
		if (j > 0 && map_lines[i] && map_lines[i][0] != '\n' && map_lines[i][0])
			return (1);
		if (j == 0)
			i++;
	}
	return (0);
}
