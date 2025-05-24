#include "cube3D.h"

void	init_window(t_mlx *vars)
{
	vars->mlx = mlx_init();
	if (!vars->mlx)
		(exit(3), free(vars));
	vars->win = mlx_new_window(vars->mlx, W_WIDTH, W_HEIGHT, W_NAME);
	if (!vars->win)
	{
		free(vars->mlx);
		free(vars);
		exit(1);
	}
}
