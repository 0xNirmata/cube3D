#include "cube3D.h"

void	keys_up_down(t_mlx *vars, int keycode)
{
	double	npos_x;
	double	npos_y;

	printtab(vars->parsing->map);
	if (keycode == K_W || keycode == K_UP)
	{
		npos_y = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_x = vars->player->pos[1] + vars->player->dir[1] * MS;
		printf("player pos before (%f, %f) and (%d, %d)\n", npos_y, npos_x, (int)npos_y, (int)npos_x);
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_y;
			vars->player->pos[1] = npos_x;

		}
		printf("player pos (%f, %f)\n", npos_y, npos_x);
	}
	else if (keycode == K_S || keycode == K_DOWN)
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
void	key_left_right(t_mlx *vars, int keycode)
{
	// double	ndir_x;

	if (keycode == K_LEFT)
	{
		printf("Enter left\n");
		vars->player->ang += -RS;
		if (vars->player->ang < 0)
			vars->player->ang = 6.2832 + vars->player->ang;
	}
	if (keycode == K_RIGHT)
	{
		printf("Enter right\n");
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

	printf("player angle rad-> [%f]\n", vars->player->ang);
}
int	input_handling(int keycode, t_mlx *vars)
{
	if (keycode == K_Q || keycode == K_ESC)
		exit_code(0, vars);
	keys_up_down(vars, keycode);
	key_left_right(vars, keycode);
	render_frame(vars, vars->parsing);
	return (0);
}
