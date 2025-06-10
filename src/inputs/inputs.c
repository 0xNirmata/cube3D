#include "cube3D.h"

void	print_map(t_mlx *vars)
{
	int	i;

	i = 0;
	if (!vars->parsing->map)
		return ((void)printf("Erreur map inexistante\n"));
	while (i < vars->parsing->map_height)
	{
		printf("%s\n", (char *)vars->parsing->map[i]);
		i++;
	}
}

/*void	keys_up_down(t_mlx *vars)
{
	double	npos_x;
	double	npos_y;

	if (vars->keys->w || vars->keys->up)
	{
		npos_y = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_x = vars->player->pos[1] + vars->player->dir[1] * MS;
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_y;
			vars->player->pos[1] = npos_x;

		}
	}
	else if (vars->keys->s || vars->keys->down)
	{
		npos_y = vars->player->pos[0] - vars->player->dir[0] * MS;
		npos_x = vars->player->pos[1] - vars->player->dir[1] * MS;
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_y;
			vars->player->pos[1] = npos_x;
		}
	}
}*/

void	keys_up_down(t_mlx *vars)
{
	double	npos_x;
	double	npos_y;

	print_map(vars);
	if (vars->keys->w || vars->keys->up)
	{
		npos_y = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_x = vars->player->pos[1] + vars->player->dir[1] * MS;
		printf("%d\n%d\n", (int)npos_x, (int)npos_y);
		printf("%c", vars->parsing->map[(int)npos_y][(int)npos_x]);
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
	else if (vars->keys->s || vars->keys->down)
	{
		npos_y = vars->player->pos[0] - vars->player->dir[0] * MS;
		npos_x = vars->player->pos[1] - vars->player->dir[1] * MS;
		printf("%d\n%d\n", (int)npos_x, (int)npos_y);
		printf("%c", vars->parsing->map[(int)npos_y][(int)npos_x]);
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
}

void	key_left_right(t_mlx *vars)
{
	if (vars->keys->a || vars->keys->left)
	{
		vars->player->ang -= RS;
		if (vars->player->ang < 0)
			vars->player->ang += 2 * M_PI;
	}
	if (vars->keys->d || vars->keys->right)
	{
		vars->player->ang += RS;
		if (vars->player->ang > 2 * M_PI)
			vars->player->ang -= 2 * M_PI;
	}
	vars->player->dir[0] = cos(vars->player->ang);
	vars->player->dir[1] = sin(vars->player->ang);
	vars->player->plane[0] = -sin(vars->player->ang) * FOV;
	vars->player->plane[1] = cos(vars->player->ang) * FOV;
}
