#include "cube3D.h"

int	input_handling(int keycode, t_mlx *vars)
{
	printf("Input press -> %d\n", keycode);
	if (keycode == K_Q || keycode == K_ESC)
		exit_code(0, vars);
	return (0);
}
