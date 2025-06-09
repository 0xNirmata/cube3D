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

void	init_vars(t_mlx **vars, t_parsing *parsing)
{
	char **tab;

	*vars = (t_mlx *)smalloc(*vars, sizeof(t_mlx));
	(*vars)->img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->walls = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon1 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon2 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon3 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon4 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon5 = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->weapon_frame_id = -1;

	(*vars)->player = (t_player *)smalloc(*vars, sizeof(t_player));
	(*vars)->parsing = parsing;
	(*vars)->ray = (t_ray *)smalloc(*vars, sizeof(t_ray));

	(*vars)->parsing->no_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->so_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->ea_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	(*vars)->parsing->we_texture.img = (t_img *)smalloc(*vars, sizeof(t_img));
	
	tab = alloc_biggest_line((*vars)->parsing->map, '1');
	fill_new_map(tab, (*vars)->parsing->map);
	ft_freetab((*vars)->parsing->map, 1);
	(*vars)->parsing->map = tab;
	printtab((*vars)->parsing->map);
	define_map_borders((*vars)->parsing);
	printf("\n\n");
	get_player_pos((*vars)->parsing->map, (*vars)->player->pos,
		(*vars)->player->dir);
	init_player_angle(*vars, parsing, (*vars)->player);
	// printf("player->posx -> %f ;; player->posy -> %f\ndirx -> %f ;; diry -> %f\n", (*vars)->player->pos[0], (*vars)->player->pos[1], (*vars)->player->dir[0], (*vars)->player->dir[1]);
}
