/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_gnl.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: k10nn <k10nn@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:07:51 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/18 17:14:41 by k10nn            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	get_next_line(int fd, char **line, t_cub *cub)
{
	static char	*buff = NULL;
	int			ret;

	*line = NULL;
	ret = 1;
	if (ft_free_buff(&buff, line, cub) == 1)
		return (0);
	if (fd < 0 || BUFFER_SIZE <= 0 || !line)
		return (-1);
	if (buff)
		ret = ft_copy(line, &buff);
	if (ret == 0)
		return (1);
	if (buff == NULL)
		ret = ft_read_and_copy(fd, line, &buff);
	else
		ret = read(fd, buff, BUFFER_SIZE);
	if (ret <= 0)
		return (ft_eof(ret, &buff, line));
	return (1);
}

int	ft_check(char *str)
{
	int		i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

int ft_copy(char **line, char **buff)
{
	int		start;
	char	*temp;
	char	*line_temp;

	start = ft_check(*buff);
	temp = NULL;
	line_temp = *line;
    if (start >= 0)
    {
        temp = ft_substr(*buff, 0, start);
        *line = ft_strjoin(*line, temp);
        free(temp);
        free(line_temp);
        *buff = ft_subbuff(*buff, start + 1, ft_strlen(*buff) - start);
        return 0;
    }
    if (*line)
        temp = *line;
    *line = ft_strjoin(*line, *buff);
    free(temp);
    if (*buff && *line)
    	return (1);
	else
    	return (-1);
}

// comment: OLD VERSION TO COMPARE IF ERROR
// int	ft_copy(char **line, char **buff) //25 lines
// {
// 	int		start;
// 	char	*temp;
// 	char	*line_temp;

// 	start = ft_check(*buff);
// 	if (start >= 0)
// 	{
// 		temp = ft_substr(*buff, 0, start);
// 		line_temp = *line;
// 		*line = ft_strjoin(*line, temp);
// 		free(temp);
// 		free(line_temp);
// 		*buff = ft_subbuff(*buff, start + 1, (ft_strlen(*buff) - start));
// 		return (0);
// 	}
// 	else
// 	{
// 		temp = NULL;
// 		if (*line)
// 			temp = *line;
// 		*line = ft_strjoin(*line, *buff);
// 		if (temp)
// 			free(temp);
// 		return (1);
// 	}
// 	return (-1);
// }

int	ft_eof(int ret, char **buff, char **line)
{
	if (ret == -1)
		return (-1);
	free(*buff);
	*buff = NULL;
	if (*line == NULL)
	{
		*line = malloc(sizeof(char) * 1);
		*line[0] = 0;
	}
	return (0);
}

int	ft_free_buff(char **buff, char **line, t_cub *cub)
{
	if (cub->err == 2 && *buff)
	{
		free(*buff);
		*line = NULL;
		return (1);
	}
	return (0);
}
