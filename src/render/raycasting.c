#include "cube3D.h"

unsigned int	get_pixel_color(int x, int y, t_mlx *mlx)
{
	int		color;
	// char	*pixel;

	if (x < 0 || x >= 128 || y < 0 || y >= 128)
	{
		printf("yes hors limite\n");
		return (0xFF00FF);
	}

	// pixel = img->img + (y * img->line_len + x * (img->bpp / 8));

	// color = *(unsigned int *)pixel;
	// printf("pixel (%d,%d) = %#08x\n", x, y, mlx->parsing->no_texture.colors_hex_tab[y][x]);
	if (mlx->ray->side == 0)
		color =  mlx->side_tex->colors_hex_tab[y][x];
	else 
		color = mlx->front_tex->colors_hex_tab[y][x];
	return (color);
}

void calculate_wall_height(t_mlx *mlx, int x, int tex_x)
{
	int y;
	int lineHeight;
	int drawStart;
	int drawEnd;
	double step;
	double tex_pos;
	int tex_y;
	unsigned int color;

	lineHeight = (int)(W_HEIGHT / mlx->ray->wall_dist);
	drawStart = -lineHeight / 2 + W_HEIGHT / 2;
	if (drawStart < 0)
		drawStart = 0;
	drawEnd = lineHeight / 2 + W_HEIGHT / 2;
	if (drawEnd >= W_HEIGHT)
		drawEnd = W_HEIGHT - 1;
	step = (double)TEX_H / lineHeight;
	// printf("step = %f , %d %d, %f\n", step, TEX_H, lineHeight, (double)(TEX_H / lineHeight));
	tex_pos = ((double)(drawStart - W_HEIGHT / 2 + lineHeight / 2)) * step;
	y = drawStart;
	while (y < drawEnd)
	{
		tex_y = (int)tex_pos & (TEX_H - 1);
		tex_pos += step;
		color = get_pixel_color(tex_x, tex_y, mlx);
		mlx->walls->pixel = y * mlx->walls->line_len + x * (mlx->walls->bpp / 8);
		*(unsigned int *)(mlx->walls->img_buff + mlx->walls->pixel) = color;
		y++;
	}
}

// void	check_wall_orientation(t_mlx *mlx)
// {
// 	if (mlx->ray->side == 0)
// 	{
// 		if (mlx->ray->dir[0] > 0)
// 			mlx->ray->wall_orientation = WEST;
// 		else
// 			mlx->ray->wall_orientation = EAST;
// 	}
// 	else
// 	{
// 		if (mlx->ray->dir[1] > 0)
// 			mlx->ray->wall_orientation = NORTH;
// 		else
// 			mlx->ray->wall_orientation = SOUTH;
// 	}
// }
int len_map_height(char **tab)
{
	int i = 0;

	while (tab[i])
	{
		i++;
	}
	return (i);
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
		int map_width = ft_strlen(mlx->parsing->map[0]);
		int map_height = len_map_height(mlx->parsing->map);
		if (mlx->ray->map_pos[1] < 0 || mlx->ray->map_pos[1] >= map_height
			|| mlx->ray->map_pos[0] < 0 || mlx->ray->map_pos[0] >= map_width)
		{
			mlx->ray->hit = 1;
			return;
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
		}
		
void send_ray(t_mlx *mlx, int x)
		{
	t_player *player = mlx->player;

	double camera_x;
	camera_x = 2.0 * x / (double)W_WIDTH - 1;
	mlx->ray->pos[1] = player->pos[0];
	mlx->ray->pos[0] = player->pos[1];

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
	int pixel_tab_pos;
	double wall_hit_pos;

	vars->walls->img = mlx_new_image(vars->mlx, W_WIDTH, W_HEIGHT);
	vars->walls->img_buff = mlx_get_data_addr(vars->walls->img, &vars->walls->bpp, &vars->walls->line_len, &vars->walls->endian);

	x = 0;
	int y = 0;
	while (y < W_HEIGHT)
	{
		x = 0;
		while (x < W_WIDTH)
		{
			vars->walls->pixel = (y * vars->walls->line_len)
				+ (x * (vars->walls->bpp / 8));
			if (y < W_HEIGHT / 2)
				*(unsigned int *)(vars->walls->img_buff + vars->walls->pixel) = vars->parsing->c_color;
			else
				*(unsigned int *)(vars->walls->img_buff + vars->walls->pixel) = vars->parsing->f_color;
			x++;
		}
		y++;
	}
	x = 0;
	while ( x < W_WIDTH)
	{
		send_ray(vars, x);
		if (vars->ray->side == 0)
			wall_hit_pos = vars->ray->pos[1] + vars->ray->wall_dist * vars->ray->dir[1];
		else
			wall_hit_pos = vars->ray->pos[0] + vars->ray->wall_dist * vars->ray->dir[0];
		wall_hit_pos -= (floor(wall_hit_pos)); // on enelve ce que ya apres l'unite pour recup la pos sur le wall et pas le monde
		pixel_tab_pos = wall_hit_pos * TEX_W;
		calculate_wall_height(vars, x, pixel_tab_pos);
		x++;
	}
	mlx_put_image_to_window(vars->mlx, vars->win, vars->walls->img, 0, 0);
	mlx_destroy_image(vars->mlx, vars->walls->img);
}

void	init_player_angle(t_mlx *vars, t_parsing *data, t_player *player)
{
	if (data->spawn_orientation == 'S')
		player->ang = 90 * (M_PI / 180);
	if (data->spawn_orientation == 'N')
		player->ang = 270 * (M_PI / 180);
	if (data->spawn_orientation == 'E')
		player->ang = 0 * (M_PI / 180);
	if (data->spawn_orientation == 'W')
		player->ang = 180 * (M_PI / 180);

	if (vars->player->ang > 3.14)
		vars->front_tex = &vars->parsing->no_texture;
	else
		vars->front_tex = &vars->parsing->so_texture;
	if (vars->player->ang >=  1.57 && vars->player->ang <= 4.71)
		vars->side_tex = &vars->parsing->ea_texture;
	else
		vars->side_tex = &vars->parsing->we_texture;	
}