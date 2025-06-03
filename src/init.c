#include "cube3D.h"

void	get_player_dir(char c, double *dir)
{
	if (c == 'N')
	{
		dir[0] = 0.0f;
		dir[1] = 0.0f;
	}
	else if (c == 'S')
	{
		dir[0] = 1.0f;
		dir[1] = 1.0f;
	}
	else if (c == 'W')
	{
		dir[0] = 1.0f;
		dir[1] = 0.0f;
	}
	else if (c == 'E')
	{
		dir[0] = 0.0f;
		dir[1] = 1.0f;
	}
}

void	get_player_pos(char **map, double *pos, double *dir)
{
	int	x;
	int	y;

	(void)dir;
	x = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (ft_strchr("NWES", map[x][y]))
			{
				pos[0] = x + 0.5;
				pos[1] = y + 0.5;
				get_player_dir(map[x][y], dir);
				map[x][y] = 0;
				return ;
			}
			y++;
		}
		x++;
	}
}

void	init_vars(t_mlx **vars, t_parsing *parsing)
{
	*vars = (t_mlx *)smalloc(*vars, sizeof(t_mlx));
	(*vars)->img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->player = (t_player *)smalloc(*vars, sizeof(t_player));
	(*vars)->parsing = parsing;
	get_player_pos((*vars)->parsing->map, (*vars)->player->pos,
		(*vars)->player->dir);
	printf("player->posx -> %f ;; player->posy -> %f\ndirx -> %f ;; diry -> %f\n", (*vars)->player->pos[0], (*vars)->player->pos[1], (*vars)->player->dir[0], (*vars)->player->dir[1]);
}


void send_ray(t_player *player, double dir_x, double dir_y)
{
	int i;
	double camera;
	double ray_x;
	double ray_y;

	i = 0;
	while ( i < W_WIDTH)
	{
		camera = 2 * i / (double)W_WIDTH - 1;	
		ray_x = dir_x + -sin(player->ang) * FOV;
		ray_y = dir_y + cos(player->ang) * FOV;
		dda();
		i++;
	}
}

void	set_player_angle(t_parsing *data, t_player *player)
{
	if (data->spawn_orientation == 'N')
		player->ang = 90 * (M_PI / 180);
	if (data->spawn_orientation == 'S')
		player->ang = 270 * (M_PI / 180);
	if (data->spawn_orientation == 'E')
		player->ang = 0 * (M_PI / 180);
	if (data->spawn_orientation == 'W')
		player->ang = 180 * (M_PI / 180);
	send_ray(player, cos(player->ang), sin(player->ang));
}