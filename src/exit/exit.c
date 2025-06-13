#include "cube3D.h"

int	exit_game(t_mlx *vars)
{
	free_all(vars);
	free_parsing(vars->parsing);
	printf("\n\n\n CAME EXIT \n\n\n\n");
	mlx_destroy_window(vars->mlx, vars->win);
	mlx_destroy_display(vars->mlx);
	free(vars->mlx);
	free(vars);
	printf("Fin de jeu\n");
	exit(0);
}

int	exit_code(int code, t_mlx *vars)
{
	free_all(vars);
	free_parsing(vars->parsing);
	mlx_destroy_window(vars->mlx, vars->win);
	mlx_destroy_display(vars->mlx);
	free(vars->mlx);
	free(vars);
	exit(code);
}
