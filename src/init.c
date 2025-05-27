#include "cube3D.h"

void	get_player_pos(char **map, double *posx, double *posy, double *dir)
{
	int	x;
	int	y;
	(void)dir;

	x = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (ft_strchr("NWES", map[x][y]))
			{
				*posx = x + 0.5;
				*posy = y + 0.5;
				get_player_dir(map, dir);
				return ;
			}
			y++;
		}
		x++;
	}
}

/*void	init_player(t_player *player, double posx, double posy, )
{
}*/

void	init_vars(t_mlx **vars, t_parsing *parsing)
{
	double	posx;
	double	posy;
	double	dir;

	*vars = (t_mlx *)smalloc(*vars, sizeof(t_mlx));
	(*vars)->img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->player = (t_player *)smalloc(*vars, sizeof(t_player));
	(*vars)->parsing = parsing;
	get_player_pos((*vars)->parsing->map, &posx, &posy, &dir);
	printf("posx -> %f ;; posy -> %f \n", posx, posy);
	//init_player((*vars)->player, posx, posy, dir);
}