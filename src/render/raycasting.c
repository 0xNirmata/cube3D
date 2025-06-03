#include "cube3D.h"

void calculate_wall_height(t_mlx *mlx)
{
	int lineHeight;
	int drawStart;
	int drawEnd;

	lineHeight = (int)W_HEIGHT / mlx->ray->wall_dist;
	drawStart = W_HEIGHT / 2 + -lineHeight / 2;
	if(drawStart < 0)
		drawStart = 0;
	drawEnd = lineHeight / 2 + W_HEIGHT / 2;	
	if(drawEnd >= W_HEIGHT)
		drawEnd = W_HEIGHT - 1;
}

void	dda(t_mlx *mlx)
{
	mlx->ray->hit = 0;
	while (!mlx->ray->hit)
	{
		if (mlx->ray->side_dist[0] < mlx->ray->side_dist[1])
		{
			mlx->ray->side_dist[0] += mlx->ray->delta_dist[0];
			mlx->ray->map_pos[0] += mlx->ray->step[0];
			mlx->ray->side = 0;
		}
		else
		{
			mlx->ray->side_dist[1] += mlx->ray->delta_dist[1];
			mlx->ray->map_pos[1] += mlx->ray->step[1];
			mlx->ray->side = 1;
		}
		if (mlx->parsing->map[mlx->ray->map_pos[1]][mlx->ray->map_pos[0]] == '1')
			mlx->ray->hit = 1;
	}
	if (mlx->ray->side == 0)
		mlx->ray->wall_dist = (mlx->ray->map_pos[0] - mlx->ray->pos[0]
				+ (1 - mlx->ray->step[0]) / 2) / mlx->ray->dir[0];
	else
		mlx->ray->wall_dist = (mlx->ray->map_pos[1] - mlx->ray->pos[1]
				+ (1 - mlx->ray->step[1]) / 2) / mlx->ray->dir[1];
	printf("wall dist = %f\n", mlx->ray->wall_dist);
}

void send_ray(t_mlx *mlx, int x)
{
	t_player *player = mlx->player;

	double camera_x;
	camera_x = 2.0 * x / (double)W_WIDTH - 1;
	mlx->ray->pos[0] = player->pos[0];
	mlx->ray->pos[1] = player->pos[1];

	// Rayon dans le monde (selon angle + FOV)
	mlx->ray->dir[0] = cos(player->ang + camera_x * FOV);
	mlx->ray->dir[1] = sin(player->ang + camera_x * FOV);
	
	// Map position actuelle
	mlx->ray->map_pos[0] = (int)mlx->ray->pos[0];
	mlx->ray->map_pos[1] = (int)mlx->ray->pos[1];

	// Longueur pour traverser une case x ou y
	mlx->ray->delta_dist[0] = fabs(1.0 / mlx->ray->dir[0]);
	mlx->ray->delta_dist[1] = fabs(1.0 / mlx->ray->dir[1]);

	// Calcul du pas et de la distance initiale aux bords
	if (mlx->ray->dir[0] < 0)
	{
		mlx->ray->step[0] = -1;
		mlx->ray->side_dist[0] = (mlx->ray->pos[0] - mlx->ray->map_pos[0]) * mlx->ray->delta_dist[0];
	}
	else
	{
		mlx->ray->step[0] = 1;
		mlx->ray->side_dist[0] = (mlx->ray->map_pos[0] + 1.0 - mlx->ray->pos[0]) * mlx->ray->delta_dist[0];
	}
	if (mlx->ray->dir[1] < 0)
	{
		mlx->ray->step[1] = -1;
		mlx->ray->side_dist[1] = (mlx->ray->pos[1] - mlx->ray->map_pos[1]) * mlx->ray->delta_dist[1];
	}
	else
	{
		mlx->ray->step[1] = 1;
		mlx->ray->side_dist[1] = (mlx->ray->map_pos[1] + 1.0 - mlx->ray->pos[1]) * mlx->ray->delta_dist[1];
	}
	dda(mlx);
}


void	raycasting(t_mlx *vars)
{
	int x;


	x = 0;
	while ( x < W_WIDTH)
	{
		send_ray(vars, x);
		x++;
	}
}

void	init_player_angle(t_parsing *data, t_player *player)
{
	if (data->spawn_orientation == 'N')
		player->ang = 90 * (M_PI / 180);
	if (data->spawn_orientation == 'S')
		player->ang = 270 * (M_PI / 180);
	if (data->spawn_orientation == 'E')
		player->ang = 0 * (M_PI / 180);
	if (data->spawn_orientation == 'W')
		player->ang = 180 * (M_PI / 180);
}