/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:23 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/29 21:41:37 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

static int	ft_atoi3_validate(const char *str, t_cub *cub);

int	ft_atoi2(const char *str, t_cub *cub)
{
	int		sum;

	sum = 0;
	if (str[1] != ' ' || ft_charinstr((char *)str, ',') == 1)
		cub->err = 2;
	while (str[cub->i] == ' ' || str[cub->i] == '\t' \
		|| str[cub->i] == ',' || str[cub->i] == '\n' \
		|| str[cub->i] == '\r' || str[cub->i] == '\v'
		|| str[cub->i] == '\f')
		cub->i++;
	if (str[cub->i] == '-' || str[cub->i] == '+')
		cub->err = 2;
	while (str[cub->i] >= '0' && str[cub->i] <= '9')
	{
		if (sum > 21474636)
			break ;
		sum = (sum * 10) + (str[cub->i] - 48);
		cub->i++;
	}
	while (str[cub->i] >= '0' && str[cub->i] <= '9')
		cub->i++;
	return (sum);
}


static unsigned long create_rgb(int r, int g, int b)
{
    return ((r & 0xff) << 16) + ((g & 0xff) << 8) + (b & 0xff);
}

int	is_valid_rgb(int v)
{
	if (v > 255 || v < 0)
		return (0);
	return (1);
}

int	ft_trim_and_atoi(const char *str, const char *set)
{
	char	*value;
	int		converted;

	if (!str)
		return (0);
	value = ft_strtrim(str, set);
	converted = ft_atoi(value);
	free(value);
	return (converted);
}

int	ft_atoi3(const char *str, t_cub *cub)
{
	int		r;
	int		g;
	int		b;
	int		i;
	char	**rgb;

	if (str[1] != ' ')
		cub->err = 2;
	if (!ft_atoi3_validate(str, cub))
		return (-1);
	rgb = ft_split(str, ',');
	r = ft_trim_and_atoi(rgb[0], " CF\t\n\r\v\f");
	g = ft_trim_and_atoi(rgb[1], " \t\n\r\v\f");
	b = ft_trim_and_atoi(rgb[2], " \t\n\r\v\f");
	if (!is_valid_rgb(r) || !is_valid_rgb(g) || !is_valid_rgb(b))
		cub->err = 2;
	cub->indic2 = 6;
	i = 0;
	while (rgb[i])
	{
		free(rgb[i]);
		i++;
	}
	free(rgb);
	return (create_rgb(r,g,b));
}

static int	ft_atoi3_validate(const char *str, t_cub *cub)
{
	char	**rgb;
	char	*current;
	int		i;
	int		j;
	int		has_error;

	rgb = ft_split(str, ',');
	i = 0;
	has_error = 0;
	while (rgb[i])
	{
		j = 0;
		current = ft_strtrim(rgb[i], " CF\t\n\r\v\f");
		if (!current[j])
			has_error = 1;
		while (current[j])
		{
			if (current[j] < '0' || current[j] > '9')
				has_error = 1;
			j++;
		}
		free(current);
		free(rgb[i]);
		i++;
	}
	free(rgb);
	if (has_error || i != 3)
	{
		cub->err = 2;
		return (0);
	}
	return (1);
}

int	ft_emptyline(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '\t' && str[i] != ' ' && str[i] != '\0' \
			&& str[i] != '\n' && str[i] != '\r' && str[i] != '\v' \
			&& str[i] != '\f')
			return (1);
		i++;
	}
	return (0);
}

int	ft_nb_comma(const char *str)
{
	int	i;
	int	j;

	i = -1;
	j = 0;
	while (str[++i])
	{
		if (str[i] == ',')
			j++;
	}
	return (j);
}
