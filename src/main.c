#include "cube3D.h"

int	main(int argc, char **argv)
{
	t_mlx		*vars;
	t_parsing	*data;

	data = (t_parsing *)malloc(sizeof(t_parsing));
	if (!verify_parsing(argc, argv, data))
	{
		printf("not parsing\n");
		return (free_parsing(data), 1);
	}
	init_vars(&vars, data);
	vars->parsing = data;
	init_window(vars);
	setup_hooks(vars);
	fill_background(vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop_hook(vars->mlx, render_frame, vars);
	mlx_loop(vars->mlx);
	free_parsing(data);
	return (0);
}
