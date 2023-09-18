#include "../inc/cub3d.h"

int		main(int argc, char **argv)
{
	t_cub cub;

	cub.save = 0;
	ft_init(&cub);
	if (argc == 2 || (argc == 3 && ft_check_save(argv[2]) == 1))
	{
		if (argc == 3)
			cub.save = 1;
		ft_cub(argv[1], &cub);
	}
	else
		write(1, "Error\nInvalid arguments\n", 30);
}

int		ft_cub(char *str, t_cub *cub)
{
	int			i;

	i = 0;
	while (str[i] != '\0')
		i++;
	while (str[i] != '.')
	{
		i--;
		if (i == 0)
		{
			ft_error(cub, "Invalid map name\n");
			return (0);
		}
	}
	if (str[i + 1] == 'c' && str[i + 2] == 'u' && str[i + 3] == 'b')
		ft_parsing(str, cub);
	else
		ft_error(cub, "Invalid map name\n");
	return (0);
}
