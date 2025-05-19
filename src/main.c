#include "cube3D.h"

int	main(int argc, char **argv)
{
	(void)argc;
	(void)argv;
	t_mlx	*vars;

	vars = (t_mlx *)malloc(sizeof(t_mlx));
	if (!vars)
		exit(5);
	init_window(vars);
	mlx_hook(vars->win, KeyPress, KeyPressMask, input_handling, vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop(vars->mlx);
	return (0);
}
