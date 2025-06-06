#include "cube3D.h"

void	keys_up_down(t_mlx *vars, int keycode)
{
	double	npos_x;
	double	npos_y;

	if (keycode == K_W || keycode == K_UP)
	{
		printf("Enter move forward\n");
		npos_x = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] + vars->player->dir[1] * MS;
		if (vars->parsing->map[(int)npos_y][(int)((vars->player->pos[0]
				+ vars->player->dir[0]) * (MS + 0.1))] != '1')
			vars->player->pos[0] += npos_x * MS;
		if (vars->parsing->map[(int)vars->player->pos[1]][(int)npos_x] != '1')
			vars->player->pos[1] += npos_y * MS;
	}
	if (keycode == K_S || keycode == K_DOWN)
	{
		printf("Enter move forward\n");
		npos_x = vars->player->pos[0] - vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] - vars->player->dir[1] * MS;
		if (vars->parsing->map[(int)npos_y][(int)((vars->player->pos[0]
				- vars->player->dir[0]) * (MS + 0.1))] != '1')
			vars->player->pos[0] -= npos_x * MS;
		if (vars->parsing->map[(int)vars->player->pos[1]][(int)npos_x] != '1')
			vars->player->pos[1] -= npos_y * MS;
	}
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
