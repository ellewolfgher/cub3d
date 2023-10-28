/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/19 20:43:15 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/28 20:19:50 by ewolfghe         ###   ########.fr       */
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

void	*ft_calloc(size_t nmemb, size_t size)
{
	void			*alloc;
	int				over;
	unsigned char	*ptr;

	over = nmemb * size;
	if (over == 0 || over / nmemb != size)
		return (NULL);
	alloc = (void *) malloc(over);
	if (alloc == NULL)
		return (NULL);
	ptr = (unsigned char *) alloc;
	size = 0;
	while ((int)size < over)
	{
		ptr[size] = 0;
		size++;
	}
	return (alloc);
}
