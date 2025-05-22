#include "cube3D.h"

void	fill_background(t_mlx *vars)
{
	int	x;
	int	y;

	vars->img->img = mlx_new_image(vars->mlx, W_WIDTH, W_HEIGHT);
	vars->img->img_buff = mlx_get_data_addr(vars->img->img, &vars->img->bpp, &vars->img->line_len, &vars->img->endian);
	y = 0;
	while (y < W_HEIGHT)
	{
		x = 0;
		while (x < W_WIDTH)
		{
			vars->img->pixel = (y * vars->img->line_len)
				+ (x * (vars->img->bpp / 8));
			if (y < W_HEIGHT / 2)
				*(unsigned int *)(vars->img->img_buff + vars->img->pixel) = 0xff5733;
			else
				*(unsigned int *)(vars->img->img_buff + vars->img->pixel) = 0x33ffff;
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(vars->mlx, vars->win, vars->img->img, 0, 0);
	mlx_destroy_image(vars->mlx, vars->img->img);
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
