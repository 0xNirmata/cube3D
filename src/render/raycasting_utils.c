#include "cube3D.h"

unsigned int	get_pixel_color(int x, int y, t_mlx *mlx)
{
	int	color;

	if (x < 0 || x >= 128 || y < 0 || y >= 128)
	{
		printf("yes hors limite\n");
		return (0xFF00FF);
	}
	if (mlx->ray->side == 0)
	{
		if (mlx->ray->dir[0] > 0)
			color = mlx->parsing->ea_texture.colors_hex_tab[y][x];
		else
			color = mlx->parsing->we_texture.colors_hex_tab[y][x];
		color = (color & 0xfefefe) >> 1;
	}
	else
	{
		if (mlx->ray->dir[1] > 0)
			color = mlx->parsing->so_texture.colors_hex_tab[y][x];
		else
			color = mlx->parsing->no_texture.colors_hex_tab[y][x];
	}
	return (color);
}
