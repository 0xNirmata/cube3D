#include "cube3D.h"

void	cast_ray(t_mlx *vars, double camx)
{
	t_ray	*r;
	double	delta;

	r = &vars->ray;
	init_ray(vars, r, camx);
	ray_step(vars, r);
	dda(vars, r);
	if (r->side == 0)
		delta = r->pos[0] - vars->player->pos[0] + (1 - r->step[0]) * 0.5;
	else
		delta = r->pos[1] - vars->player->pos[1] + (1 - r->step[1]) * 0.5;

}

void	raycasting(t_mlx *vars)
{
	int		x;
	double	camx;

	x = 0;
	while (x < W_WIDTH)
	{
		camx = 2 * x / (double)W_WIDTH - 1;
		cast_ray(vars, camx);
		x++;
	}
}
