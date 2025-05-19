#include "cube3D.h"

void	fill_background(t_mlx *vars)
{
	int	i;
	int	y;

	i = 0;
	while (i != W_HEIGHT)
	{
		y = 0;
		while (y != W_WIDTH)
		{
			if (i < W_HEIGHT / 2)
				mlx_pixel_put(vars->mlx, vars->win, y, i, 0xff5733);
			else
				mlx_pixel_put(vars->mlx, vars->win, y, i, 0x33ffff);
			y++;
		}
		i++;
	}
}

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
	fill_background(vars);
}
