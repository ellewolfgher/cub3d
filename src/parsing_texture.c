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

int		ft_path_texture(char *str, char **text, t_cub *cub, int j)
{
	cub->count2 = 0;
	if (*text != NULL)
	{
		cub->err = 2;
		return (0);
	}
	if (ft_charinstr(str, '.') == 0 || ft_charinstr(str, '/') == 0
			|| ft_strlen_dot(str) <= 2)
		cub->err = 2;
	while (str[j] != '.')
	{
		if (str[j] != ' ' && str[j] != '.')
			cub->err = 2;
		j++;
	}
	if (!(*text = (char *)(malloc(sizeof(char) * (ft_strlen_dot(str) + 1)))))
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

void	ft_texture(char *str, t_cub *cub)
{
	int			i;
	static int	j;

	i = 0;
	j = 0;
	if (str[i] == 'S' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->no, cub, 2);
	else if (str[i] == 'N' && str[i + 1] == 'O')
		ft_path_texture(str, &cub->so, cub, 2);
	else if (str[i] == 'E' && str[i + 1] == 'A')
		ft_path_texture(str, &cub->we, cub, 2);
	else if (str[i] == 'W' && str[i + 1] == 'E')
		ft_path_texture(str, &cub->ea, cub, 2);
	else if (str[i] == 'S' && str[i + 1] != 'O')
		ft_path_texture(str, &cub->sp, cub, 1);
	else if (str[0] != 'N' && str[0] != 'S' && str[0] != 'W' && str[0] != 'E'
			&& str[0] != 'R' && str[0] != 'F' && str[0] != 'C'
			&& str[0] > 65 && str[0] < 122)
		cub->err = 2;
	j++;
}

void	ft_color_resolution(char **str, t_cub *cub)
{
	int			i;

	i = 0;
	cub->i = 1;
	if (cub->sizeline > 0 && (cub->no == NULL || cub->so == NULL ||
				cub->we == NULL || cub->ea == NULL || cub->sp == NULL))
		cub->err = 2;
	if ((cub->no != NULL || cub->so != NULL || cub->we != NULL ||
				cub->ea != NULL || cub->sp != NULL) && (cub->rx == 0
				|| cub->ry == 0))
		cub->err = 2;
	if (*str[i] == 'R')
	{
		if (cub->rx != 0 && cub->ry != 0)
			cub->err = 2;
		cub->rx = ft_atoi2(*str, cub);
		cub->ry = ft_atoi2(*str, cub);
		if (ft_atoi2(*str, cub) > 0 || cub->rx == 0 || cub->ry == 0)
			cub->err = 2;
	}
	else if (*str[i] == 'F')
		cub->f = ft_atoi3(*str, cub);
	else if (*str[i] == 'C')
		cub->c = ft_atoi3(*str, cub);
}
