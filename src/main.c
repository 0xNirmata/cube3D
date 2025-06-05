#include "cube3D.h"

int	main(int argc, char **argv)
{
	t_mlx		*vars;
	t_parsing	data;

	if (!verify_parsing(argc, argv, &data))
	{
		printf("not parsing\n");
		return (free_parsing(&data), 1);
	}
	init_vars(&vars, &data);
	vars->parsing = &data;
	init_window(vars);
	render_frame(vars, &data);
	// mlx_hook(vars->win, KeyPress, KeyPressMask, input_handling, vars);
	mlx_hook(vars->win, DestroyNotify, ButtonPressMask, exit_game, vars);
	mlx_loop(vars->mlx);
	free_parsing(&data);
	return (0);
}
