/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_save.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewolfghe <ewolfghe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:08:20 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/09/25 11:15:46 by ewolfghe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_save(t_cub *cub)
{
	int	fd;
	int	x;
	int	y;

	y = cub->ry;
	if ((fd = open("./image.bmp", O_CREAT | O_RDWR)) == -1) // Normi: Assignment in control structure
		ft_error(cub, "Unable to create .bmp\n");
	ft_header(cub, fd);
	while (y >= 0)
	{
		x = 0;
		while (x < cub->rx)
		{
			write(fd, &cub->data.addr[y * cub->data.line_length / 4 + x],
				4);
			x++;
		}
		y--;
	}
	system("chmod 777 image.bmp");
	ft_error(cub, "Jk --save ok\n");
}

int	ft_check_save(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	if (str[i - 1] == 'e' && str[i - 2] == 'v' && str[i - 3] == 'a' \
		&& str[i - 4] == 's' && str[i - 5] == '-' && str[i - 6] == '-' \
		&& ft_strlen(str) < 7)
		return (1);
	else
		return (0);
}

void	ft_header(t_cub *cub, int fd)
{
	int	tmp;

	write(fd, "BM", 2);
	tmp = 14 + 40 + 4 * cub->rx * cub->ry;
	write(fd, &tmp, 4);
	tmp = 0;
	write(fd, &tmp, 2);
	write(fd, &tmp, 2);
	tmp = 54;
	write(fd, &tmp, 4);
	tmp = 40;
	write(fd, &tmp, 4);
	write(fd, &cub->rx, 4);
	write(fd, &cub->ry, 4);
	tmp = 1;
	write(fd, &tmp, 2);
	write(fd, &cub->data.bits_per_pixel, 2);
	tmp = 0;
	write(fd, &tmp, 4);
	write(fd, &tmp, 4);
	write(fd, &tmp, 4);
	write(fd, &tmp, 4);
	write(fd, &tmp, 4);
	write(fd, &tmp, 4);
}
