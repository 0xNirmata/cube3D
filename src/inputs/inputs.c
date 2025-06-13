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

void	key_lr(t_mlx *vars)
{
	double	npos_x;
	double	npos_y;

	if (vars->keys->d)
	{
		npos_y = vars->player->pos[0] + vars->player->dir[1] * MS;
		npos_x = vars->player->pos[1] - vars->player->dir[0] * MS;
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_y;
			vars->player->pos[1] = npos_x;
		}
	}
	else if (vars->keys->a)
	{
		npos_y = vars->player->pos[0] - vars->player->dir[1] * MS;
		npos_x = vars->player->pos[1] + vars->player->dir[0] * MS;
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_y;
			vars->player->pos[1] = npos_x;
		}
	}
}

void	key_lr_cam(t_mlx *vars)
{
	if (vars->keys->left)
	{
		vars->player->ang -= RS;
		if (vars->player->ang < 0)
			vars->player->ang += 2 * M_PI;
	}
	if (vars->keys->right)
	{
		vars->player->ang += RS;
		if (vars->player->ang > 2 * M_PI)
			vars->player->ang -= 2 * M_PI;
	}
	vars->player->dir[0] = sin(vars->player->ang);
	vars->player->dir[1] = cos(vars->player->ang);
}
