/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:03 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/20 21:24:54 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

char	*strjoin_free(char *s1, char *s2)
{
	char	*result;

	result = ft_strjoin(s1, s2);
	free(s1);
	return (result);
}

char	*read_file(int fd, t_cub *cub)
{
	char	*str;
	char	*file_content;
	int		ret;

	ret = 1;
	file_content = NULL;
	ret = get_next_line(fd, &str, cub);
	file_content = strjoin_free(file_content, str);
	file_content = strjoin_free(file_content, "\n");
	free(str);
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (!ret)
		{
			free(str);
			break ;
		}
		file_content = strjoin_free(file_content, str);
		file_content = strjoin_free(file_content, "\n");
		free(str);
	}
	file_content = strjoin_free(file_content, "\n");
	return (file_content);
}

void	ft_parsing(char *file, t_cub *cub)
{
	int		fd;
	char	*file_content;
	char	**lines;
	int		i;

	if ((fd = open(file, O_DIRECTORY)) != -1) //identifier "O_DIRECTORY" is undefined
		ft_error(cub, "Invalid: is a directory\n");
	if ((fd = open(file, O_RDONLY)) == -1) //Normi: Assignment in control structure
		ft_error(cub, "Invalid .cub file\n");
	cub->err = 0;
	file_content = read_file(fd, cub);
	lines = ft_split(file_content, '\n');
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
	free(file_content);
	close(fd);
	if (!ft_has_texture_paths(cub) || !ft_has_colors(cub))
		ft_error(cub, "Parsing error detected\n");
	if (cub->sizeline == 0 || cub->nblines == 0)
		ft_error(cub, "Map missing\n");
	ft_parse_map(file, cub);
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

int	ft_path_texture(char *str, char **text, t_cub *cub, int j) //Normi: 25 lines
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
	*text = (char *)(malloc(sizeof(char) * (ft_strlen_dot(str) + 1)));
	if (!*text)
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

void	ft_color_resolution(char *str, t_cub *cub)
{
	cub->i = 1;
	if (!str || !*str)
		return ;
	if (*str == 'F')
		cub->f = ft_atoi3(str, cub);
	else if (*str == 'C')
		cub->c = ft_atoi3(str, cub);
}
