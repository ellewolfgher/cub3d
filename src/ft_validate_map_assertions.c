/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_validate_map_assertions.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/19 20:42:58 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/19 21:23:10 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	has_left_empty_space(char c, char *line, char *prev_line, char *next_line, int index)
{
	(void)(prev_line);
	(void)(next_line);
	if (line[index] == c && ft_is_map_space(line[ft_to_unsigned(index - 1)]))
		return (1);
	return (0);
}

int	has_top_empty_space(char c, char *line, char *prev_line, char *next_line, int index)
{
	(void)(next_line);
	if (line[index] == c && ft_is_map_space(ft_gchar(prev_line, index)))
		return (1);
	return (0);
}

int	has_right_empty_space(char c, char *line, char *prev_line, char *next_line, int index)
{
	(void)(prev_line);
	(void)(next_line);
	if (line[index] == c && ft_is_map_space(line[index + 1]))
		return (1);
	return (0);
}

int	has_bottom_empty_space(char c, char *line, char *prev_line, char *next_line, int index)
{
	(void)(prev_line);
	if (line[index] == c && ft_is_map_space(ft_gchar(next_line, index)))
		return (1);
	return (0);
}
