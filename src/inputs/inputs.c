#include "cube3D.h"

void	keys_up_down(t_mlx *vars)
{
	double	npos_x;
	double	npos_y;

	if (vars->keys->w || vars->keys->up)
	{
		printf("dir 0 = %f\n", vars->player->dir[0]);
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
		printf("key down pressed\n");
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
	if (vars->keys->a)
	{
		vars->player->ang -= RS;
		if (vars->player->ang < 0)
			vars->player->ang += 2 * M_PI;
	}
	if (vars->keys->d)
	{
		vars->player->ang += RS;
		if (vars->player->ang > 2 * M_PI)
			vars->player->ang -= 2 * M_PI;
	}
	vars->player->dir[0] = sin(vars->player->ang);
	vars->player->dir[1] = cos(vars->player->ang);
}