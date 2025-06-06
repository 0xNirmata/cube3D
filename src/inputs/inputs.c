#include "cube3D.h"

void	keys_up_down(t_mlx *vars, int keycode)
{
	double	npos_x;
	double	npos_y;

	if (keycode == K_W || keycode == K_UP)
	{
		npos_x = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] + vars->player->dir[1] * MS;
		// Vérifier si la case cible (npos_x, npos_y) est libre
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
	else if (keycode == K_S || keycode == K_DOWN)
	{
		npos_x = vars->player->pos[0] - vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] - vars->player->dir[1] * MS;
		// Vérifier si la case cible (npos_x, npos_y) est libre
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
}

/*void	keys_up_down(t_mlx *vars, int keycode)
{
	double	npos_x;
	double	npos_y;

	if (keycode == K_W || keycode == K_UP)
	{
		printf("player_posx -> %f ;; player_dirx -> %f\n", vars->player->pos[0],
			vars->player->dir[0]);
		printf("player_posy -> %f ;; player_diry -> %f\n", vars->player->pos[1],
			vars->player->dir[1]);
		npos_x = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] + vars->player->dir[1] * MS;
		printf("npox -> %f ;; npoy -> %f\n", npos_x, npos_y);
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
	else if (keycode == K_S || keycode == K_DOWN)
	{
		printf("player_posx -> %f ;; player_dirx -> %f\n", vars->player->pos[0],
			vars->player->dir[0]);
		printf("player_posy -> %f ;; player_diry -> %f\n", vars->player->pos[1],
			vars->player->dir[1]);
		npos_x = vars->player->pos[0] + vars->player->dir[0] * MS;
		npos_y = vars->player->pos[1] + vars->player->dir[1] * MS;
		printf("npox -> %f ;; npoy -> %f\n", npos_x, npos_y);
		if (vars->parsing->map[(int)npos_y][(int)npos_x] != '1')
		{
			vars->player->pos[0] = npos_x;
			vars->player->pos[1] = npos_y;
		}
	}
}*/
/*void	key_left_right(t_mlx *vars, int keycode)
{
}*/
int	input_handling(int keycode, t_mlx *vars)
{
	if (keycode == K_Q || keycode == K_ESC)
		exit_code(0, vars);
	keys_up_down(vars, keycode);
	// key_left_right(vars, keycode);
	render_frame(vars, vars->parsing);
	return (0);
}
