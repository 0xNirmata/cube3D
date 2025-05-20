#include "cube3D.h"

void	fill_background(t_mlx *vars)
{
	char	*buffer;
	int		pixel;
	int		endian;
	void	*img;

	int x, y;
	int bpp;      // bits par pixel
	int line_len; // longueur d'une ligne en octets
	// Créer une image pour le rendu
	img = mlx_new_image(vars->mlx, W_WIDTH, W_HEIGHT);
	buffer = mlx_get_data_addr(img, &bpp, &line_len, &endian);
	// Remplir le buffer de l'image
	y = 0;
	while (y < W_HEIGHT)
	{
		x = 0;
		while (x < W_WIDTH)
		{
			// Calculer la position du pixel dans le buffer
			pixel = (y * line_len) + (x * (bpp / 8));
			// Plafond (moitié supérieure) : couleur 0xff5733
			if (y < W_HEIGHT / 2)
				*(unsigned int *)(buffer + pixel) = 0xff5733;
			// Sol (moitié inférieure) : couleur 0x33ffff
			else
				*(unsigned int *)(buffer + pixel) = 0x33ffff;
			x++;
		}
		y++;
	}
	// Afficher l'image dans la fenêtre
	mlx_put_image_to_window(vars->mlx, vars->win, img, 0, 0);
	// Détruire l'image pour éviter les fuites de mémoire
	mlx_destroy_image(vars->mlx, img);
}

void	init_window(t_mlx *vars)
{
	vars->mlx = mlx_init();
	if (!vars->mlx)
		(exit(3), free(vars));
	vars->win = mlx_new_window(vars->mlx, W_WIDTH, W_HEIGHT, W_NAME);
	if (!vars->win)
	{
		free(vars->mlx);
		free(vars);
		exit(1);
	}
	fill_background(vars);
}
