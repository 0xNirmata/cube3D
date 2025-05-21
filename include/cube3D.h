#ifndef CUBE3D_H
# define CUBE3D_H

/* #include "mlx.h" */

/* COLOR */
# define RED "\033[0;31m"
# define WHITE "\x1B[37m"
# define BLACK "\033[0;30m"
# define GREEN "\033[0;32m"
# define MAGENTA "\033[0;35m"
# define CYAN "\033[0;36m"
# define RESET "\033[0m"
# define BRED "\033[1;31m"

# include "libft.h"
# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
/* MAPS CONST */
# define PLAYER 2
# define WALL_END 3
/*STRUCT*/
typedef struct s_parsing
{
	char	**map;
	char	*NO;
	char	*SO;
	char	*WE;
	char	*EA;
	char	*C;
	char	*F;
	char	spawn_orientation;
	t_list	*list;
}			t_parsing;

/************** CUBE3D **************/
int			cube3D(void);

/*PARSING*/
int			verify_parsing(int argc, char **argv, t_parsing *data);
int			fill_datas(t_parsing *data, int file);
int			is_str_num(char *str);
int			tab_size(char **tab);
int			is_valid_color_tab(char **tab);
int			check_datas(t_parsing *data);
int			check_textures_orientation(t_parsing *data, char *line,
				int *data_infos);
int			check_empty_line(char *str);
void		printtab(char **tab);
int			check_map_content(t_parsing *data);
char		**alloc_biggest_line(char **tab);
void		fill_new_map(char **newmap, char **oldmap);
int			count_char(char **tab, char c);
int			is_str_num_player(char *str, t_parsing *data);
int			check_char_in_map(char **tab);
/*FREE*/
char		**ft_freetab(char **tab, int is_malloc);
void		free_parsing(t_parsing *data);
#endif
