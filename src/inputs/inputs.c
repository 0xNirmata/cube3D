#include "cube3D.h"

void	keys_up_down(t_mlx *vars)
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
}
void	key_left_right(t_mlx *vars)
{
	// double	ndir_x;

	if (vars->keys->a)
	{
		// printf("Enter left\n");
		vars->player->ang += -RS;
		if (vars->player->ang < 0)
			vars->player->ang = 6.2832 + vars->player->ang;
	}
	if (vars->keys->d)
	{
		// printf("Enter right\n");
		vars->player->ang += RS;
		if (vars->player->ang > 6.2832)
			vars->player->ang = vars->player->ang - 6.2832;
	}
	if (vars->player->ang > 4.71)
		vars->front_tex = &vars->parsing->no_texture;
	else
		vars->front_tex = &vars->parsing->so_texture;
	if (vars->player->ang >=  4.71 && vars->player->ang <= 1.5701)
		vars->side_tex = &vars->parsing->ea_texture;
	else
		vars->side_tex = &vars->parsing->we_texture;

	// printf("player angle rad-> [%f]\n", vars->player->ang);
}
