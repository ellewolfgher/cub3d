/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:03 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/28 16:31:13 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

char	*read_file(int fd)
{
	char	*str;
	char	*file_content;
	char	*temp;

	file_content = NULL;
	str = get_next_line(fd);
	temp = file_content;
	file_content = ft_strjoin(file_content, str);
	free(temp);
	while (str)
	{
		free(str);
		str = get_next_line(fd);
		if (!str)
		{
			free(str);
			return (file_content);
		}
		temp = file_content;
		file_content = ft_strjoin(file_content, str);
		free(temp);
	}
	free(str);
	return (file_content);
}

void	ft_parsing(char *file, t_cub *cub)
{
	char	*file_content;

	file_content = ft_parse_file(cub, file);
	if (!ft_has_texture_and_colors(cub))
	{
		free(file_content);
		ft_error(cub, "Error!\nParsing error detected\n");
	}
	if (cub->sizeline == 0 || cub->nblines == 0)
	{
		free(file_content);
		ft_error(cub, "Error!\nMap missing\n");
	}
	ft_parse_map(file_content, cub);
}

void	ft_texture(char *str, t_cub *cub)
{
	int			i;
	static int	j = 0;

	i = 0;
	if (str[i] == 'S' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->so, cub, 2);
	else if (str[i] == 'N' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->no, cub, 2);
	else if (str[i] == 'E' && str[i + 1] == 'A')
		ft_path_texture(str, &cub->we, cub, 2);
	else if (str[i] == 'W' && str[i + 1] == 'E')
		ft_path_texture(str, &cub->ea, cub, 2);
	else if (str[i] == 'S' && str[i + 1] != 'O')
		ft_path_texture(str, &cub->sp, cub, 1);
	else if (str[0] != 'N' && str[0] != 'S' && str[0] != 'W' && str[0] != 'E' \
			&& str[0] != 'F' && str[0] != 'C' \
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
	*text = ft_substr(str, j, ft_strlen_dot(str));
	return (0);
}

void	ft_color_resolution(char *str, t_cub *cub)
{
	cub->i = 1;
	if (!str || !*str)
		return ;
	if (*str == 'F')
	{
		if (cub->f != -1)
			ft_error(cub, "Error!\nFloor color already declared\n");
		cub->f = ft_atoi3(str, cub);
	}
	else if (*str == 'C')
	{
		if (cub->c != -1)
			ft_error(cub, "Error!\nCeiling color already declared\n");
		cub->c = ft_atoi3(str, cub);
	}
}
