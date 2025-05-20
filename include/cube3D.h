#ifndef CUBE3D_H
# define CUBE3D_H

# include "libft.h"
# include "mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define W_NAME "cube3D"
# define W_WIDTH 1080
# define W_HEIGHT 720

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

typedef struct s_parsing
{
	char		**map;
	char		*spawn_orientation;
	char		*no;
	char		*so;
	char		*we;
	char		*ea;
	char		*c;
	char		*f;
}				t_parsing;

typedef struct s_mlx
{
	void		*mlx;
	void		*win;
	t_parsing	*p;
}				t_mlx;

/** WINDOW */
void			init_window(t_mlx *vars);

/** INPUTS */
int				input_handling(int keycode, t_mlx *vars);

/** EXIT */
int				exit_game(t_mlx *vars);
int				exit_code(int code, t_mlx *vars);

#endif
