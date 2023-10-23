/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/19 20:43:15 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/23 19:29:06 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	ft_is_map_space(char c)
{
	if (c == ' ' || c == '\t' || c == 0)
		return (1);
	return (0);
}

int	ft_to_unsigned(int n)
{
	if (n < 0)
		return (0);
	return (n);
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
	if (str && str[0] != ' ' && str[0] != '\t'
		&& str[0] != '1' && str[0] != '0')
		return (1);
	return (0);
}
