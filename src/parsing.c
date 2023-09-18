#include "../inc/cub3d.h"

int		ft_parse_map(char *file, t_cub *cub)
{
	int			fd;
	int			ret;
	char		*str;

	ret = 1;
	str = NULL;
	fd = open(file, O_RDONLY);
	if (!(cub->map = malloc(sizeof(char*) * cub->nblines)))
		return (0);
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (cub->insidemap == 1 && ft_emptyline(str) == 0 &&
				cub->count < cub->nblines)
			cub->blankline = 1;
		if ((cub->insidemap = ft_valid_map(str, cub)) == 1)
		{
			cub->count++;
			ft_copy_map(str, cub);
		}
		free(str);
	}
	close(fd);
	ft_init_sprite(cub);
	return (0);
}

void	ft_parsing(char *file, t_cub *cub)
{
	int			fd;
	int			ret;
	char		*str;

	ret = 1;
	str = NULL;
	if ((fd = open(file, O_DIRECTORY)) != -1)
		ft_error(cub, "Invalid: is a directory\n");
	if ((fd = open(file, O_RDONLY)) == -1)
		ft_error(cub, "Invalid .cub file\n");
	cub->err = 0;
	while (ret != 0)
	{
		ret = get_next_line(fd, &str, cub);
		if (cub->err == 2)
			ft_error(cub, "Parsing error detected\n");
		ft_color_resolution(&str, cub);
		ft_texture(str, cub);
		ft_map(str, cub);
		free(str);
	}
	close(fd);
	if (cub->sizeline == 0 || cub->nblines == 0)
		ft_error(cub, "Map missing\n");
	ft_parse_map(file, cub);
}
