#include "cube3D.h"

void	fill_background(t_mlx *vars)
{
	// int	x;
	// int	y;

	// vars->img->img = mlx_new_image(vars->mlx, W_WIDTH, W_HEIGHT);
	// vars->img->img_buff = mlx_get_data_addr(vars->img->img, &vars->img->bpp, &vars->img->line_len, &vars->img->endian);

	vars->parsing->no_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->no, &vars->parsing->no_texture.width, &vars->parsing->no_texture.height);
	vars->parsing->so_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->so, &vars->parsing->so_texture.width, &vars->parsing->so_texture.height);
	vars->parsing->ea_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->ea, &vars->parsing->ea_texture.width, &vars->parsing->ea_texture.height);
	vars->parsing->we_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->we, &vars->parsing->we_texture.width, &vars->parsing->we_texture.height);

	vars->parsing->no_texture.img->img_buff = mlx_get_data_addr(vars->parsing->no_texture.img->img, &vars->parsing->no_texture.img->bpp, &vars->parsing->no_texture.img->line_len, &vars->parsing->no_texture.img->endian);
	vars->parsing->so_texture.img->img_buff = mlx_get_data_addr(vars->parsing->so_texture.img->img, &vars->parsing->so_texture.img->bpp, &vars->parsing->so_texture.img->line_len, &vars->parsing->so_texture.img->endian);
	vars->parsing->ea_texture.img->img_buff = mlx_get_data_addr(vars->parsing->ea_texture.img->img, &vars->parsing->ea_texture.img->bpp, &vars->parsing->ea_texture.img->line_len, &vars->parsing->ea_texture.img->endian);
	vars->parsing->we_texture.img->img_buff = mlx_get_data_addr(vars->parsing->we_texture.img->img, &vars->parsing->we_texture.img->bpp, &vars->parsing->we_texture.img->line_len, &vars->parsing->we_texture.img->endian);
	// y = 0;

	// while (y < W_HEIGHT)
	// {
	// 	x = 0;
	// 	while (x < W_WIDTH)
	// 	{
	// 		vars->img->pixel = (y * vars->img->line_len)
	// 			+ (x * (vars->img->bpp / 8));
	// 		if (y < W_HEIGHT / 2)
	// 			*(unsigned int *)(vars->img->img_buff + vars->img->pixel) = data->c_color;
	// 		else
	// 			*(unsigned int *)(vars->img->img_buff + vars->img->pixel) = data->f_color;
	// 		x++;
	// 	}
	// 	y++;
	// }
	// mlx_put_image_to_window(vars->mlx, vars->win, vars->img->img, 0, 0);
	// mlx_destroy_image(vars->mlx, vars->img->img);
}

int	render_frame(t_mlx		*vars)
{
	static int counter = 0;
	struct timeval tv;
	static time_t last_sec = 0;
	time_t curtime;
	static char *str = NULL;
	char *tmp;

	update(vars);
	gettimeofday(&tv, NULL);
	curtime = tv.tv_sec;

	if (last_sec == 0 || curtime > last_sec)
	{
		vars->fps = counter;
		free(str);
		tmp = ft_itoa(vars->fps);
		str = ft_strjoin("FPS : ", tmp);
		free(tmp);
		last_sec = curtime + 1;
		counter = 0;
	}
	counter++;
	fill_background(vars);
	raycasting(vars);
	mlx_string_put(vars->mlx, vars->win, 10, 20, 0xFFFFFF, str);
	return (0);
}

