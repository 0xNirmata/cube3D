#include "cube3D.h"

void	cam_movement(t_mlx *vars, int opcode)
{
	static int	left;
	static int	right;

	if (opcode == K_A)
		return ;
	else if (opcode == K_D)
		return ;
}

int	input_handling(int keycode, t_mlx *vars)
{
	if (keycode == K_Q || keycode == K_ESC)
		exit_code(0, vars);
	if (keycode == K_A || keycode == K_LEFT)
		cam_movement(vars, K_A);
	if (keycode == K_D || keycode == K_RIGHT)
		cam_movement(vars, K_D);
	if (keycode == K_W || keycode == K_UP)
		player_movement(vars, K_W);
	if (keycode == K_S || keycode == K_DOWN)
		player_movement(vars, K_S);
	return (0);
}
