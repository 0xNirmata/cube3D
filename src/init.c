#include "cube3D.h"

void	get_player_dir(char c, double *dir)
{
	if (c == 'N')
	{
		dir[0] = 0.0f;
		dir[1] = -1.0f;
	}
	else if (c == 'S')
	{
		dir[0] = 0.0f;
		dir[1] = 1.0f;
	}
	else if (c == 'W')
	{
		dir[0] = -1.0f;
		dir[1] = 0.0f;
	}
	else if (c == 'E')
	{
		dir[0] = 1.0f;
		dir[1] = 0.0f;
	}
}

void	get_player_pos(char **map, double *pos, double *dir)
{
	int	x;
	int	y;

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
				map[x][y] = '0';
				return ;
			}
			y++;
		}
		x++;
	}
}

void	init_player_angle(t_mlx *vars, t_parsing *data, t_player *player)
{
	if (data->spawn_orientation == 'S')
		player->ang = 3 * (M_PI / 2);
	if (data->spawn_orientation == 'N')
		player->ang = (M_PI / 2);
	if (data->spawn_orientation == 'E')
		player->ang = 0;
	if (data->spawn_orientation == 'W')
		player->ang = M_PI;
	if (vars->player->ang > 3.14)
		vars->front_tex = &vars->parsing->no_texture;
	else
		vars->front_tex = &vars->parsing->so_texture;
	if (vars->player->ang >= 1.57 && vars->player->ang <= 4.71)
		vars->side_tex = &vars->parsing->ea_texture;
	else
		vars->side_tex = &vars->parsing->we_texture;
}

static void	allocate_structures(t_mlx **vars, t_parsing *parsing)
{
	*vars = (t_mlx *)smalloc(*vars, sizeof(t_mlx));
	(*vars)->walls = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->wp1 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->wp2 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->wp3 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->wp4 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->wp5 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon_frame_id = -1;
	(*vars)->player = (t_player *)smalloc(*vars, sizeof(t_player));
	(*vars)->parsing = parsing;
	(*vars)->ray = (t_ray *)smalloc(*vars, sizeof(t_ray));
	(*vars)->parsing->no_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->so_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->ea_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->we_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
}

void	init_vars(t_mlx **vars, t_parsing *parsing)
{
	char	**tab;

	allocate_structures(vars, parsing);
	tab = alloc_biggest_line((*vars)->parsing->map, '1');
	fill_new_map(tab, (*vars)->parsing->map);
	ft_freetab((*vars)->parsing->map, 1);
	(*vars)->parsing->map = tab;
	define_map_borders((*vars)->parsing);
	get_player_pos((*vars)->parsing->map, (*vars)->player->pos,
		(*vars)->player->dir);
	init_player_angle(*vars, parsing, (*vars)->player);
}
