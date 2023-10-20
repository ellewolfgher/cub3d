/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_validate_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/16 21:36:19 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/20 20:47:20 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

static int	has_line_valid_map_chars(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '0' && line[i] != '1' \
				&& line[i] != '2' && line[i] != 'N' && line[i] != 'S' \
				&& line[i] != 'E' && line[i] != 'W' && line[i] != '\n' \
				&& line[i] != '\t')
		{
			return (0);
		}
		i++;
	}
	return (1);
}

static int	is_valid_map_line(char *line, char *prev_line, char *next_line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (
			has_empty_space_around('0', line, prev_line, next_line, i) ||
			has_empty_space_around('N', line, prev_line, next_line, i) ||
			has_empty_space_around('W', line, prev_line, next_line, i) ||
			has_empty_space_around('S', line, prev_line, next_line, i) ||
			has_empty_space_around('E', line, prev_line, next_line, i)
		)
			return (0);
		i++;
	}
	return (1);
}

static int	count_map_lines(char **map_lines, t_cub *cub)
{
	int		i;
	int		lines;

	i = 0;
	lines = 0;
	if (!map_lines || !map_lines[i] || !map_lines[i][0])
		return (0);
	while (map_lines[i] && map_lines[i][0] != ' ' && map_lines[i][0] != '\t' && map_lines[i][0] != '1' && map_lines[i][0] != '0')
		i++;
	while (map_lines[i])
	{
		lines++;
		i++;
	}
	cub->nblines = lines;
	return (lines);
}

static char	*get_line(char **map_lines, int index)
{
	if (index < 0)
		return (NULL);
	return (map_lines[index]);
}

int	ft_map(char **map_lines, t_cub *cub)
{
	int		line_length;
	char	*line;
	char	*prev_line;
	char	*next_line;
	int		i;

	i = 0;
	if (count_map_lines(map_lines, cub) == 0)
		return (2);
	while (map_lines[i])
	{
		while (map_lines[i] && map_lines[i][0] != ' ' && map_lines[i][0] != '\t' && map_lines[i][0] != '1' && map_lines[i][0] != '0')
			i++;
		line = map_lines[i];
		prev_line = get_line(map_lines, i - 1);
		next_line = get_line(map_lines, i + 1);
		if (!has_line_valid_map_chars(prev_line))
			prev_line = NULL;
		if (!has_line_valid_map_chars(next_line))
			next_line = NULL;
		if (!has_line_valid_map_chars(line))
			return (2);
		if (!is_valid_map_line(line, prev_line, next_line))
			return (2);
		line_length = ft_strlen(map_lines[i]);
		if (line_length > cub->sizeline)
			cub->sizeline = line_length;
		i++;
	}
	return (0);
}
