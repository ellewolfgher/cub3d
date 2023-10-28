/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmatos-s <kmatos-s@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 11:37:11 by ewolfghe          #+#    #+#             */
/*   Updated: 2023/10/28 18:19:43 by kmatos-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>
# include "../mlx/mlx.h"

# define ROTATE_LEFT	65361
# define ROTATE_RIGHT	65363
# define FORWARD_W		119
# define BACK_S			115
# define RIGHT_D		100
# define LEFT_A			97
# define BUFFER_SIZE	4096
# define WINDOW_WIDTH	800
# define WINDOW_HEIGHT	640

# define DIR_NO	0
# define DIR_SO	1
# define DIR_WE	2
# define DIR_EA	3
# define DIR_SP	4

typedef struct s_sprxy
{
	double			x;
	double			y;
}					t_sprxy;

typedef struct s_sprite
{
	int				nbspr;
	int				*order;
	double			*dist;
	double			spritex;
	double			spritey;
	double			invdet;
	double			transformx;
	double			transformy;
	int				spritescreenx;
	int				spriteheight;
	int				drawstartx;
	int				drawstarty;
	int				drawendy;
	int				drawendx;
	int				spritewidth;
	double			*zbuffer;
}					t_sprite;

typedef struct s_texture
{
	int				texdir;
	double			wallx;
	int				texx;
	int				texy;
	double			step;
	double			texpos;
}					t_texture;

typedef struct s_ray
{
	double			posx;
	double			posy;
	double			dirx;
	double			diry;
	double			planx;
	double			plany;
	double			raydirx;
	double			raydiry;
	double			camerax;
	int				mapx;
	int				mapy;
	double			sidedistx;
	double			sidedisty;
	double			deltadistx;
	double			deltadisty;

	int				stepx;
	int				stepy;
	int				hit;
	int				side;
	double			perwalldist;
	int				lineheight;
	int				drawstart;
	int				drawend;
	double			movespeed;
	double			rotspeed;
	int				x;
}					t_ray;

typedef struct s_data
{
	void			*mlx_ptr;
	void			*mlx_win;
	void			*img;
	int				*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	int				forward;
	int				back;
	int				left;
	int				right;
	int				rotate_left;
	int				rotate_right;
	int				width;
	int				height;
	void			*img2;
	int				*addr2;
}					t_data;

typedef struct s_cub
{
	int				rx;
	int				ry;
	int				i;
	int				f;
	int				c;
	char			*no;
	char			*so;
	char			*we;
	char			*ea;
	char			*sp;
	int				nblines;
	int				sizeline;
	char			**map;
	char			depart;
	int				dx;
	int				dy;
	int				indic2;
	int				indic3;
	int				save;
	int				screenx;
	int				screeny;
	int				err;
	int				multiplayer;
	int				blankline;
	int				insidemap;
	int				count;
	int				count2;
	int				sum;
	int				errcharmap;
	t_data			texture[5];
	t_data			data;
	t_ray			ray;
	t_texture		t;
	t_sprite		s;
	t_sprxy			*sxy;
}					t_cub;

int				ft_atoi2(const char *str, t_cub *cub);
int				ft_atoi3(const char *str, t_cub *cub);
void			ft_calc(t_cub *cub, int i);
int				ft_charinstr(char *str, char c);
int				ft_check_save(char *str);
int				ft_color_column(t_cub *cub);
void			ft_color_resolution(char *str, t_cub *cub);
int				ft_copy_map(char *str, t_cub *cub);
int				ft_cub(char *str, t_cub *cub);
int				ft_depart(char c, t_cub *cub, int i, int j);
void			ft_dist_order(t_cub *cub);
void			ft_dist_order2(t_cub *cub);
void			ft_draw_spr(t_cub *cub, int y, int texx, int stripe);
void			ft_draw_texture(t_cub *cub, int x, int y);
void			ft_drawstartend(t_cub *cub);
int				ft_emptyline(char *str);
void			ft_error(t_cub *cub, char *str);
void			ft_error2(t_cub *cub);
int				ft_exit(t_cub *cub);
void			ft_forward_back(t_cub *cub);
void			ft_get_texture(t_cub *cub);
void			ft_header(t_cub *cub, int fd);
void			ft_init(t_cub *cub);
void			ft_init_dir(t_cub *cub);
void			ft_init_map(t_cub *cub);
void			ft_init_ray(t_cub *cub);
void			ft_init_ray2(t_cub *cub);
void			ft_init_ray3(t_cub *cub);
void			ft_init_sprite(t_cub *cub);
void			ft_init_sprite2(t_cub *cub, int i, int j, int k);
void			ft_init_sprite_allocations(t_cub *cub);
void			ft_init_texture(t_cub *cub);
void			ft_ippray(t_cub *cub);
int				ft_key_press(int keycode, t_cub *cub);
int				ft_key_release(int keycode, t_cub *cub);
void			ft_left_right(t_cub *cub);
int				ft_map(char **map_lines, t_cub *cub);
int				ft_mlx(t_cub *cub);
int				ft_nb_comma(const char *str);
int				ft_parse_map(char *file, t_cub *cub);
void			ft_parsing(char *file, t_cub *cub);
int				ft_path_texture(char *str, char **text, t_cub *cub, int j);
int				ft_raycasting(t_cub *cub);
void			ft_rotate_left(t_cub *cub, double olddirx);
void			ft_rotate_right_left(t_cub *cub);
void			ft_save(t_cub *cub);
void			ft_sprite(t_cub *cub);
void			ft_stepsidedist(t_cub *cub);
char			*ft_strjoin(char *s1, char *s2);
char			*ft_strljoin(char *s1, char const *s2, int bytes);
char			*ft_strdup(const char *s);
char			*ft_strchr(const char *s, int c);
int				ft_strlen(const char *str);
int				ft_strlen_dot(char *str);
char			*ft_substr(char const *s, unsigned int start, size_t len);
char			**ft_split(char const *s, char c);
char			**ft_split_inclusive(char const *s, char c);
char			*ft_strtrim(char const *s1, char const *set);
int				ft_atoi(const char *nptr);
void			ft_swap(t_cub *cub);
void			ft_texture(char *str, t_cub *cub);
void			ft_verify_errors(t_cub *cub);
char			*get_next_line(int fd);
int				ft_has_texture_and_colors(t_cub *cub);
int				ft_is_map_space(char c);
char			ft_gchar(char *str, int index);
int				has_empty_space_around(
					char *line,
					char *prev_line,
					char *next_line,
					int index
					);
char			*read_file(int fd);
int				ft_is_map_start(char *str);
char			*ft_parse_file(t_cub *cub, char *file_name);
void			ft_xpm_to_texture(char *filename, int texture_id, t_cub *cub);
unsigned long	ft_create_rgb(int r, int g, int b);
int				ft_is_valid_rgb(int v);
int				ft_trim_and_atoi(const char *str, const char *set);
int				ft_is_number(const char *str);
int				ft_is_map_broken(char **map_lines);

#endif
