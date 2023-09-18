#include "../inc/cub3d.h"

void	ft_init_ray2(t_cub *cub)
{
	if (!(cub->s.zbuffer = (double *)malloc(sizeof(double) * cub->rx)))
		exit(0);
	cub->data.forward = 0;
	cub->data.back = 0;
	cub->data.left = 0;
	cub->data.right = 0;
	cub->data.rotate_right = 0;
	cub->data.rotate_left = 0;
	cub->ray.posx = (double)cub->dx + 0.5;
	cub->ray.posy = (double)cub->dy + 0.5;
	cub->ray.dirx = 0;
	cub->ray.diry = 0;
	cub->ray.planx = 0;
	cub->ray.plany = 0;
	ft_init_dir(cub);
}

void	ft_init_ray3(t_cub *cub)
{
	cub->ray.hit = 0;
	cub->ray.perwalldist = 0;
	cub->ray.camerax = 2 * cub->ray.x / (double)cub->rx - 1;
	cub->ray.raydirx = cub->ray.dirx + cub->ray.planx * \
						cub->ray.camerax;
	cub->ray.raydiry = cub->ray.diry + cub->ray.plany * \
						cub->ray.camerax;
	cub->ray.mapx = (int)cub->ray.posx;
	cub->ray.mapy = (int)cub->ray.posy;
	cub->ray.movespeed = 0.1;
	cub->ray.rotspeed = 0.033 * 1.8;
	ft_init_ray(cub);
}

void	ft_init_texture(t_cub *cub)
{
	if (cub->ray.side == 0 && cub->ray.raydirx < 0)
		cub->t.texdir = 0;
	if (cub->ray.side == 0 && cub->ray.raydirx >= 0)
		cub->t.texdir = 1;
	if (cub->ray.side == 1 && cub->ray.raydiry < 0)
		cub->t.texdir = 2;
	if (cub->ray.side == 1 && cub->ray.raydiry >= 0)
		cub->t.texdir = 3;
	if (cub->ray.side == 0)
		cub->t.wallx = cub->ray.posy + cub->ray.perwalldist \
						* cub->ray.raydiry;
	else
		cub->t.wallx = cub->ray.posx + cub->ray.perwalldist \
						* cub->ray.raydirx;
	cub->t.wallx -= floor((cub->t.wallx));
}

void	ft_init_sprite(t_cub *cub)
{
	int i;
	int j;

	i = -1;
	cub->s.nbspr = 0;
	ft_verify_errors(cub);
	while (++i < cub->nblines)
	{
		j = -1;
		while (++j < cub->sizeline)
		{
			if (cub->map[i][j] == '2')
				cub->s.nbspr += 1;
		}
	}
	if (!(cub->sxy = (t_sprxy *)malloc(sizeof(t_sprxy) * cub->s.nbspr)))
		ft_error(cub, "Malloc sxy*");
	if (!(cub->s.order = (int *)malloc(sizeof(int) * cub->s.nbspr)))
		ft_error(cub, "Malloc s.order*");
	if (!(cub->s.dist = (double *)malloc(sizeof(double) * cub->s.nbspr)))
		ft_error(cub, "Malloc s.dist*");
	ft_init_sprite2(cub, 0, 0, 0);
	ft_mlx(cub);
}

void	ft_init_sprite2(t_cub *cub, int i, int j, int k)
{
	i = i - 1;
	while (++i < cub->nblines)
	{
		j = -1;
		while (++j < cub->sizeline)
		{
			if (cub->map[i][j] == '2')
			{
				cub->sxy[k].x = (double)i + 0.5;
				cub->sxy[k].y = (double)j + 0.5;
				k++;
			}
		}
	}
}
