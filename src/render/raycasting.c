#include "cube3D.h"

static void	find_next_intersection(t_mlx *mlx)
{
	if (mlx->ray->dir[0] < 0)
	{
		mlx->ray->step[0] = -1;
		mlx->ray->side_dist[0] = (mlx->ray->pos[0] - mlx->ray->map_pos[0])
			* mlx->ray->delta_dist[0];
	}
	else
	{
		mlx->ray->step[0] = 1;
		mlx->ray->side_dist[0] = (mlx->ray->map_pos[0] + 1.0 - mlx->ray->pos[0])
			* mlx->ray->delta_dist[0];
	}
	if (mlx->ray->dir[1] < 0)
	{
		mlx->ray->step[1] = -1;
		mlx->ray->side_dist[1] = (mlx->ray->pos[1] - mlx->ray->map_pos[1])
			* mlx->ray->delta_dist[1];
	}
	else
	{
		mlx->ray->step[1] = 1;
		mlx->ray->side_dist[1] = (mlx->ray->map_pos[1] + 1.0 - mlx->ray->pos[1])
			* mlx->ray->delta_dist[1];
	}
}

static void	send_ray(t_mlx *mlx, int x)
{
	double	perp_wall_dist;

	calculate_vectors_dir(mlx, x);
	find_next_intersection(mlx);
	mlx->ray->hit = 0;
	dda(mlx);
	if (mlx->ray->side == 0)
		perp_wall_dist = (mlx->ray->map_pos[0] - mlx->ray->pos[0] + (1
					- mlx->ray->step[0]) / 2) / mlx->ray->dir[0];
	else
		perp_wall_dist = (mlx->ray->map_pos[1] - mlx->ray->pos[1] + (1
					- mlx->ray->step[1]) / 2) / mlx->ray->dir[1];
	mlx->ray->wall_dist = fabs(perp_wall_dist);
}

static void	draw_background(t_mlx *vars)
{
	int	x;
	int	y;

	y = 0;
	while (y < W_HEIGHT)
	{
		x = 0;
		while (x < W_WIDTH)
		{
			vars->walls->pixel = (y * vars->walls->line_len) + (x
					* (vars->walls->bpp / 8));
			if (y < W_HEIGHT / 2)
				*(unsigned int *)(vars->walls->img_buff
						+ vars->walls->pixel) = vars->parsing->c_color;
			else
				*(unsigned int *)(vars->walls->img_buff
						+ vars->walls->pixel) = vars->parsing->f_color;
			x++;
		}
		y++;
	}
}

static void	draw_all_walls(t_mlx *vars)
{
	int		x;
	int		pixel_tab_pos;
	double	wall_hit_pos;
	int		line_height;

	line_height = 0;
	x = 0;
	while (x < W_WIDTH)
	{
		send_ray(vars, x);
		if (vars->ray->side == 0)
			wall_hit_pos = vars->ray->pos[1] + vars->ray->wall_dist
				* vars->ray->dir[1];
		else
			wall_hit_pos = vars->ray->pos[0] + vars->ray->wall_dist
				* vars->ray->dir[0];
		wall_hit_pos -= floor(wall_hit_pos);
		pixel_tab_pos = wall_hit_pos * TEX_W;
		calculate_wall_height(vars, x, pixel_tab_pos, line_height);
		x++;
	}
}

void	raycasting(t_mlx *vars)
{
	draw_background(vars);
	draw_all_walls(vars);
	render_weapon(vars);
	mlx_put_image_to_window(vars->mlx, vars->win, vars->walls->img, 0, 0);
}
