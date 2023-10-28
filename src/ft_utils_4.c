/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/19 20:43:15 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/27 22:03:16 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

unsigned long	ft_create_rgb(int r, int g, int b)
{
	return (((r & 0xff) << 16) + ((g & 0xff) << 8) + (b & 0xff));
}

int	ft_is_valid_rgb(int v)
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

int	ft_is_number(const char *str)
{
	int		i;

	i = 0;
	if (!str[0])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}
