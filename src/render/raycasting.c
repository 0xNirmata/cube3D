#include "cube3D.h"

void	dda(t_mlx *mlx)
{
	mlx->ray->hit = 0;
	while (!mlx->ray->hit)
	{
		if (mlx->ray->side_dist[0] < mlx->ray->side_dist[1])
		{
			mlx->ray->side_dist[0] += delta_dist[0];
			map_pos[0] += mlx->ray->step[0];
			mlx->ray->side = 0;
		}
		else
		{
			mlx->ray->side_dist[1] += delta_dist[1];
			map_pos[1] += mlx->ray->step[1];
			mlx->ray->side = 1;
		}
		if (mlx->parsing->map[map_pos[1]][map_pos[0]] == '1')
			mlx->ray->hit = 1;
	}
	if (mlx->ray->side == 0)
		mlx->ray->wall_dist = (map_pos[0] - mlx->ray->pos[0]
				+ (1 - mlx->ray->step[0]) / 2) / mlx->ray->dir[0];
	else
		mlx->ray->wall_dist = (map_pos[1] - mlx->ray->pos[1]
				+ (1 - mlx->ray->step[1]) / 2) / mlx->ray->dir[1];
}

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
