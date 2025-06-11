#include "cube3D.h"

static unsigned int	get_pixel_color(int x, int y, t_mlx *mlx)
{
	int	color;

	if (x < 0 || x >= 128 || y < 0 || y >= 128)
	{
		printf("yes hors limite\n");
		return (0xFF00FF);
	}
	if (mlx->ray->side == 0)
	{
		if (mlx->ray->dir[0] > 0)
			color = mlx->parsing->ea_texture.colors_hex_tab[y][x];
		else
			color = mlx->parsing->we_texture.colors_hex_tab[y][x];
		color = (color & 0xfefefe) >> 1;
	}
	else
	{
		if (mlx->ray->dir[1] > 0)
			color = mlx->parsing->so_texture.colors_hex_tab[y][x];
		else
			color = mlx->parsing->no_texture.colors_hex_tab[y][x];
	}
	return (color);
}

void	calculate_wall_height(t_mlx *mlx, int x, int tex_x, int line_height)
{
	int		draw_start;
	int		draw_end;
	double	step;
	double	tex_pos;
	int		tex_y;

	line_height = (int)(W_HEIGHT / mlx->ray->wall_dist);
	draw_start = -line_height / 2 + W_HEIGHT / 2;
	if (draw_start < 0)
		draw_start = 0;
	draw_end = line_height / 2 + W_HEIGHT / 2;
	if (draw_end >= W_HEIGHT)
		draw_end = W_HEIGHT;
	step = (double)TEX_H / line_height;
	tex_pos = ((double)(draw_start - W_HEIGHT / 2 + line_height / 2)) * step;
	while (draw_start < draw_end)
	{
		tex_y = (int)tex_pos & (TEX_H - 1);
		tex_pos += step;
		mlx->walls->pixel = draw_start * mlx->walls->line_len + x
			* (mlx->walls->bpp / 8);
		*(unsigned int *)(mlx->walls->img_buff
				+ mlx->walls->pixel) = get_pixel_color(tex_x, tex_y, mlx);
		draw_start++;
	}
}

void	check_wall_hit(t_mlx *mlx)
{
	char	**map;

	map = mlx->parsing->map;
	if (map[mlx->ray->map_pos[1]][mlx->ray->map_pos[0]] == '1')
		mlx->ray->hit = 1;
}

void	dda(t_mlx *mlx)
{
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
		if (mlx->ray->map_pos[1] < 0
			|| mlx->ray->map_pos[1] >= mlx->parsing->map_height
			|| mlx->ray->map_pos[0] < 0
			|| mlx->ray->map_pos[0] >= mlx->parsing->map_width)
		{
			mlx->ray->hit = 1;
			return ;
		}
		check_wall_hit(mlx);
	}
}

void	calculate_vectors_dir(t_mlx *mlx, int x)
{
	t_player	*player;
	double		camera_x;
	double		aspect_ratio;

	player = mlx->player;
	aspect_ratio = (double)W_WIDTH / (double)W_HEIGHT;
	camera_x = (2.0 * x / (double)W_WIDTH - 1) * aspect_ratio;
	mlx->ray->pos[1] = player->pos[0];
	mlx->ray->pos[0] = player->pos[1];
	mlx->ray->dir[0] = cos(player->ang) + camera_x * cos(player->ang + (M_PI
				/ 2)) * tan(FOV / 2);
	mlx->ray->dir[1] = sin(player->ang) + camera_x * sin(player->ang + (M_PI
				/ 2)) * tan(FOV / 2);
	mlx->ray->map_pos[0] = (int)mlx->ray->pos[0];
	mlx->ray->map_pos[1] = (int)mlx->ray->pos[1];
	mlx->ray->delta_dist[0] = fabs(1.0 / mlx->ray->dir[0]);
	mlx->ray->delta_dist[1] = fabs(1.0 / mlx->ray->dir[1]);
}
