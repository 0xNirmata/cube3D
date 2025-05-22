#include "cube3D.h"

void	init_vars(t_mlx **vars)
{
	t_player	*ptrp;
	t_img		*ptri;

	*vars = (t_mlx *)malloc(sizeof(t_mlx));
	if (!vars)
		exit(5);
	ptrp = (t_player *)malloc(sizeof(t_player));
	if (!ptrp)
		exit(5);
	ptri = (t_img *)malloc(sizeof(t_img));
	if (!ptri)
		exit(5);
	(*vars)->img = ptri;
	(*vars)->player = ptrp;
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
