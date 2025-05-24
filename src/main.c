#include "cube3D.h"

// void	get_player_pos(char **map, double *posx, double *posy, double *dir)
// {
// 	int	x;
// 	int	y;

// 	x = 0;
// 	while (map[x])
// 	{
// 		y = 0;
// 		while (map[x][y])
// 		{
// 			if (ft_strcmp(map[x][y], "NWEO"))
// 			{
// 				posx = x;
// 				posy = y;
// 			}
// 		}
// 	}
// }

// void	init_player(t_player *player, double posx, double posy, )
// {
	
// }

void	init_vars(t_mlx **vars)
{
	// double	posx;
	// double	posy;
	// double	dir;

	// get_player_pos((*vars)->parsing->map, &posx, &posy, &dir);
	*vars = (t_mlx *)smalloc(*vars, sizeof(t_mlx));
	(*vars)->img = (t_img *)smalloc(*vars, sizeof(t_img));
	// (*vars)->player = (t_player *)smalloc(*vars, sizeof(t_player));
	// init_player((*vars)->player, posx, posy, dir);
}

int	main(int argc, char **argv)
{
	t_mlx		*vars;
	t_parsing	data;

	init_vars(&vars);
	if (!verify_parsing(argc, argv, &data))
		return (free_parsing(&data), 1);
	vars->parsing = &data;
	init_window(vars);
	render_frame(vars, &data);
	mlx_hook(vars->win, KeyPress, KeyPressMask, input_handling, vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop(vars->mlx);
	free_parsing(&data);
	return (0);
}
