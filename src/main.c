#include "cube3D.h"

int	main(int argc, char **argv)
{
	t_mlx		*vars;
	t_parsing	data;

	(void)argc;
	(void)argv;
	vars = (t_mlx *)malloc(sizeof(t_mlx));
	if (!vars)
		exit(5);
	vars->p = &data;
	init_window(vars);
	mlx_hook(vars->win, KeyPress, KeyPressMask, input_handling, vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop(vars->mlx);
	return (0);
}
