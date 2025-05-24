#include "cube3D.h"

void	init_player(t_player *player, double posx, double posy, )
{
	
}

void	init_vars(t_mlx **vars)
{
	double	posx;
	double	posy;
	double	dir;

	get_player_pos((*vars)->parsing->map, &posx, &posy, &dir);
	*vars = (t_mlx *)smalloc(vars, sizeof(t_mlx));
	(*vars)->img = (t_player *)smalloc(vars, sizeof(t_player));
	(*vars)->player = (t_img *)smalloc(vars, sizeof(t_img));
	init_player((*vars)->player, posx, posy, dir);
}

int	main(int argc, char **argv)
{
	t_mlx		*vars;
	t_parsing	data;

	if (!verify_parsing(argc, argv, &data))
		return (free_parsing(&data), 1);
	init_vars(&vars);
	vars->parsing = &data;
	init_window(vars);
	mlx_hook(vars->win, KeyPress, KeyPressMask, input_handling, vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop(vars->mlx);
	free_parsing(&data);
	return (0);
}
