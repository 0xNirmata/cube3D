#ifndef CUBE3D_H
# define CUBE3D_H

# define M_PI 3.14159265359

# include "libft.h"
# include "mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

/* COLOR */
# define RED "\033[0;31m"
# define WHITE "\x1B[37m"
# define BLACK "\033[0;30m"
# define GREEN "\033[0;32m"
# define MAGENTA "\033[0;35m"
# define CYAN "\033[0;36m"
# define RESET "\033[0m"
# define BRED "\033[1;31m"

# define W_NAME "cube3D"
# define W_WIDTH 2200
# define W_HEIGHT 1200

# define FOV 0.9
# define MS 0.08
# define RS 0.03

//? KEYS
# define K_Q 113
# define K_ESC 65307

# define K_A 97
# define K_W 119
# define K_S 115
# define K_D 100

# define K_UP 65362
# define K_DOWN 65364
# define K_RIGHT 65363
# define K_LEFT 65361

# define K_SPACE 32

# define TEX_H 128
# define TEX_W 128

typedef struct s_color
{
	char			*letters;
	unsigned long	hex_value;
	struct s_color	*next;
}					t_color;

typedef struct s_img
{
	void			*img;
	int				line_len;
	char			*img_buff;
	int				bpp;
	int				endian;
	int				pixel;
	int				height;
	int				width;
}					t_img;

typedef struct s_texture
{
	t_color			*pixel_color;
	int				height;
	int				width;
	int				cpp;
	char			*pixel_coords[128];
	unsigned int	colors_hex_tab[128][128];
	t_img			*img;
}					t_texture;

typedef struct s_parsing
{
	int				map_height;
	int				map_width;
	char			**map;
	char			*no;
	char			*so;
	char			*we;
	char			*ea;
	char			*c;
	char			*f;
	unsigned int	c_color;
	unsigned int	f_color;
	char			spawn_orientation;
	t_list			*list;
	t_texture		no_texture;
	t_texture		so_texture;
	t_texture		we_texture;
	t_texture		ea_texture;
}					t_parsing;

typedef struct s_player
{
	double			pos[2];
	double			dir[2];
	double			plane[2];
	double			ang;
}					t_player;

typedef struct s_keys
{
	int				w;
	int				s;
	int				a;
	int				d;
	int				up;
	int				down;
	int				left;
	int				right;
}					t_keys;

typedef struct s_ray
{
	int				hit;
	int				side;
	int				step[2];
	double			pos[2];
	double			dir[2];
	double			side_dist[2];
	double			wall_dist;
	int				map_pos[2];
	double			delta_dist[2];
}					t_ray;

typedef struct s_mlx
{
	void			*mlx;
	void			*win;
	t_parsing		*parsing;
	t_img			*walls;
	t_img			*wp1;
	t_img			*wp2;
	t_img			*wp3;
	t_img			*wp4;
	t_img			*wp5;
	t_img			*cur_weapon;
	t_player		*player;
	t_keys			*keys;
	t_ray			*ray;
	t_texture		*front_tex;
	t_texture		*side_tex;
	int				fps;
	time_t			shoot_time;
	int				weapon_frame_id;
	char			*last_fps_str;
}					t_mlx;

/** INIT */
void				init_vars(t_mlx **vars, t_parsing *parsing);
void				get_player_pos(char **map, double *pos, double *dir);

/** WINDOW */
void				init_window(t_mlx *vars);

/** INPUTS */
int					input_handling(int keycode, t_mlx *vars);
void				setup_hooks(t_mlx *vars);
int					key_release(int keycode, t_mlx *vars);
int					key_press(int keycode, t_mlx *vars);
int					update(t_mlx *vars);
void				keys_up_down(t_mlx *vars);
void				key_left_right(t_mlx *vars);

/*PARSING*/
int					verify_parsing(int argc, char **argv, t_parsing *data);
int					fill_datas(t_parsing *data, int file);
int					is_str_num(char *str);
int					tab_size(char **tab);
int					is_valid_color_tab(char **tab);
int					check_datas(t_parsing *data);
int					check_textures_orientation(t_parsing *data, char *line,
						int *data_infos);
int					check_empty_line(char *str);
void				printtab(char **tab);
int					check_map_content(t_parsing *data);
char				**alloc_biggest_line(char **tab, char c);
void				fill_new_map(char **newmap, char **oldmap);
int					count_char(char **tab, char c);
int					is_str_num_player(char *str, t_parsing *data);
int					check_char_in_map(char **tab);
unsigned int		rgb_to_hex(int r, int g, int b);
int					fill_colors_table(int fd, t_texture *tex);
unsigned int		str_to_ulong(char *str, char *hextab);
void				define_map_borders(t_parsing *data);
int					fill_xpm_infos(t_list *list, t_texture *tex);
void				split_every_cpp(char *str, t_texture *tex, int y);

/* RENDER */
int					render_frame(t_mlx *vars);
void				raycasting(t_mlx *vars);
void				init_all_img(t_mlx *vars);
void				render_weapon(t_mlx *vars);
void				calculate_vectors_dir(t_mlx *mlx, int x);
void				calculate_wall_height(t_mlx *mlx, int x, int tex_x,
						int line_height);
						
/*FREE*/
void				*smalloc(t_mlx *vars, size_t bits);
char				**ft_freetab(char **tab, int is_malloc);
void				free_parsing(t_parsing *data);
void				free_all(t_mlx *vars);
void				free_color_list(t_color **lst);

/** EXIT */
int					exit_game(t_mlx *vars);
int					exit_code(int code, t_mlx *vars);

/*MATHS*/
void				dda(t_mlx *mlx);

#endif
