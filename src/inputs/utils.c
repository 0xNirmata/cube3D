#include "cube3D.h"

int	key_press(int keycode, t_mlx *vars)
{
	if (keycode == K_W)
		vars->keys->w = 1;
	else if (keycode == K_S)
		vars->keys->s = 1;
	else if (keycode == K_A)
		vars->keys->a = 1;
	else if (keycode == K_D)
		vars->keys->d = 1;
	else if (keycode == K_UP)
		vars->keys->up = 1;
	else if (keycode == K_DOWN)
		vars->keys->down = 1;
	else if (keycode == K_LEFT)
		vars->keys->left = 1;
	else if (keycode == K_RIGHT)
		vars->keys->right = 1;
	else if (keycode == K_SPACE)
		vars->weapon_frame_id = 2;
	else if (keycode == K_ESC)
		exit_code(0, vars);
	return (0);
}

int	key_release(int keycode, t_mlx *vars)
{
	if (keycode == K_W)
		vars->keys->w = 0;
	else if (keycode == K_S)
		vars->keys->s = 0;
	else if (keycode == K_A)
		vars->keys->a = 0;
	else if (keycode == K_D)
		vars->keys->d = 0;
	else if (keycode == K_UP)
		vars->keys->up = 0;
	else if (keycode == K_DOWN)
		vars->keys->down = 0;
	else if (keycode == K_LEFT)
		vars->keys->left = 0;
	else if (keycode == K_RIGHT)
		vars->keys->right = 0;
	return (0);
}

int	update(t_mlx *vars)
{
	keys_up_down(vars);
	key_lr(vars);
	key_lr_cam(vars);
	return (0);
}

void	setup_hooks(t_mlx *vars)
{
	vars->keys = malloc(sizeof(t_keys));
	if (!vars->keys)
		exit_code(1, vars);
	vars->keys->w = 0;
	vars->keys->s = 0;
	vars->keys->a = 0;
	vars->keys->d = 0;
	vars->keys->up = 0;
	vars->keys->down = 0;
	vars->keys->left = 0;
	vars->keys->right = 0;
	mlx_hook(vars->win, 2, 1L << 0, key_press, vars);
	mlx_hook(vars->win, 3, 1L << 1, key_release, vars);
	mlx_loop_hook(vars->mlx, update, vars);
}
