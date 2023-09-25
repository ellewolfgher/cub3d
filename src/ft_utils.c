/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:23 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:08:24 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int		ft_atoi2(const char *str, t_cub *cub)
{
	int		sum;

	sum = 0;
	if (str[1] != ' ' || ft_charinstr((char *)str, ',') == 1)
		cub->err = 2;
	while (str[cub->i] == ' ' || str[cub->i] == '\t'
			|| str[cub->i] == ',' || str[cub->i] == '\n'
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

int		ft_atoi3(const char *str, t_cub *cub)
{
	int		verify;

	verify = 0;
	if (str[1] != ' ')
		cub->err = 2;
	ft_atoi3_check(str, cub);
	while (str[cub->i] == ' ' || str[cub->i] == '\t' || str[cub->i]
			== ',' || str[cub->i] == '\n' || str[cub->i] == '\r'
			|| str[cub->i] == '\v' || str[cub->i] == '\f')
	{
		cub->i++;
		verify = 0;
		if (str[cub->i] >= '0' && str[cub->i] <= '9')
			cub->indic2++;
		while (str[cub->i] >= '0' && str[cub->i] <= '9')
		{
			verify = (verify * 10) + str[cub->i] - 48;
			cub->sum = (cub->sum * 10) + (str[cub->i] - 48);
			cub->i++;
		}
		if (verify > 255 || verify < 0)
			cub->err = 2;
	}
	return (cub->sum);
}

void	ft_atoi3_check(const char *str, t_cub *cub)
{
	int i;
	int j;

	i = 0;
	j = 0;
	while (str[i] != ',')
		i++;
	if (str[i] == ',')
		j = 1;
	i++;
	while (str[i] == ' ')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
		i++;
	while ((str[i] < '0' || str[i] > '9') && str[i])
	{
		if (str[i] == ',')
			j++;
		i++;
	}
	if (j != 2)
		cub->err = 2;
	if (ft_nb_comma(str) != 2)
		cub->err = 2;
}

int		ft_emptyline(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '\t' && str[i] != ' ' && str[i] != '\0' &&
				str[i] != '\n' && str[i] != '\r' && str[i] != '\v'
				&& str[i] != '\f')
			return (1);
		i++;
	}
	return (0);
}

int		ft_nb_comma(const char *str)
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
