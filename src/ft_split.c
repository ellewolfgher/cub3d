/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/18 15:10:38 by kmatos-s          #+#    #+#             */
/*   Updated: 2023/10/28 17:12:59 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

static unsigned int	count_words(char const *s, char c, int inclusive)
{
	unsigned int	i;
	unsigned int	j;
	unsigned int	counter;

	i = 0;
	counter = 0;
	while (s[i])
	{
		j = 0;
		while (s[j + i] != c && s[j + i] != '\0')
			j++;
		if (inclusive && s[i + j] == c && s[i + j - 1] == c)
			counter++;
		if (j > 0)
		{
			i += j;
			counter++;
		}
		else
			i++;
	}
	return (counter);
}

static char	**fill_rows(char **rows, char const *s, char c, unsigned int n_rows)
{
	unsigned int	i;
	unsigned int	j;

	i = -1;
	while (++i < n_rows)
	{
		j = 0;
		while (*(s + j) != c && *(s + j) != '\0')
			j++;
		if (j > 0)
		{
			rows[i] = ft_substr(s, 0, j);
			if (!rows[i])
			{
				free(rows);
				return (NULL);
			}
			while (*(s + j) == c && *(s + j) != '\0')
				j++;
			s += j;
		}
		else
			s++;
	}
	return (rows);
}

static char	**fill_rows_inclusive(
	char **rows,
	char const *s,
	char c,
	unsigned int n_rows
)
{
	unsigned int	i;
	unsigned int	j;

	i = -1;
	while (++i < n_rows)
	{
		j = 0;
		while (*(s + j) != c && *(s + j) != '\0')
			j++;
		if (*(s + j) == c && *(s + j - 1) == c)
			rows[i] = ft_substr(s, 0, j + 1);
		if (j > 0)
		{
			rows[i] = ft_substr(s, 0, j);
			if (!rows[i])
			{
				free(rows);
				return (NULL);
			}
			s += j + 1;
		}
		else
			s++;
	}
	return (rows);
}

char	**ft_split(char const *s, char c)
{
	char			**splitted;
	unsigned int	rows;

	while (*s == c && *s != '\0')
		s++;
	rows = count_words(s, c, 0);
	splitted = (char **)malloc((rows + 1) * sizeof(char *));
	if (!splitted)
		return (NULL);
	splitted = fill_rows(splitted, s, c, rows);
	if (!splitted)
		return (NULL);
	splitted[rows] = NULL;
	return (splitted);
}

char	**ft_split_inclusive(char const *s, char c)
{
	char			**splitted;
	unsigned int	rows;

	while (*s == c && *s != '\0')
		s++;
	rows = count_words(s, c, 1);
	splitted = (char **)malloc((rows + 1) * sizeof(char *));
	if (!splitted)
		return (NULL);
	splitted = fill_rows_inclusive(splitted, s, c, rows);
	if (!splitted)
		return (NULL);
	splitted[rows] = NULL;
	return (splitted);
}
