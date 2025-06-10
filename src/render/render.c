#include "cube3D.h"

static void	init_img_buffers(t_mlx *vars)
{
	t_texture	*tex_no;
	t_texture	*tex_so;
	t_texture	*tex_ea;
	t_texture	*tex_we;

	tex_no = &vars->parsing->no_texture;
	tex_so = &vars->parsing->so_texture;
	tex_ea = &vars->parsing->ea_texture;
	tex_we = &vars->parsing->we_texture;
	vars->walls->img_buff = mlx_get_data_addr(vars->walls->img,
			&vars->walls->bpp, &vars->walls->line_len, &vars->walls->endian);
	tex_no->img->img_buff = mlx_get_data_addr(tex_no->img->img,
			&tex_no->img->bpp, &tex_no->img->line_len, &tex_no->img->endian);
	tex_so->img->img_buff = mlx_get_data_addr(tex_so->img->img,
			&tex_so->img->bpp, &tex_so->img->line_len, &tex_so->img->endian);
	tex_ea->img->img_buff = mlx_get_data_addr(tex_ea->img->img,
			&tex_ea->img->bpp, &tex_ea->img->line_len, &tex_ea->img->endian);
	tex_we->img->img_buff = mlx_get_data_addr(tex_we->img->img,
			&tex_we->img->bpp, &tex_we->img->line_len,
			&vars->parsing->we_texture.img->endian);
}

static void	init_weapons_buffers(t_mlx *vars)
{
	vars->wp1->img_buff = mlx_get_data_addr(vars->wp1->img, &vars->wp1->bpp,
			&vars->wp1->line_len, &vars->wp1->endian);
	vars->wp2->img_buff = mlx_get_data_addr(vars->wp2->img, &vars->wp2->bpp,
			&vars->wp2->line_len, &vars->wp2->endian);
	vars->wp3->img_buff = mlx_get_data_addr(vars->wp3->img, &vars->wp3->bpp,
			&vars->wp3->line_len, &vars->wp3->endian);
	vars->wp4->img_buff = mlx_get_data_addr(vars->wp4->img, &vars->wp4->bpp,
			&vars->wp4->line_len, &vars->wp4->endian);
	vars->wp5->img_buff = mlx_get_data_addr(vars->wp5->img, &vars->wp5->bpp,
			&vars->wp5->line_len, &vars->wp5->endian);
}

void	init_all_img(t_mlx *vars)
{
	vars->walls->img = mlx_new_image(vars->mlx, W_WIDTH, W_HEIGHT);
	vars->parsing->no_texture.img->img = mlx_xpm_file_to_image(vars->mlx,
			vars->parsing->no, &vars->parsing->no_texture.width,
			&vars->parsing->no_texture.height);
	vars->parsing->so_texture.img->img = mlx_xpm_file_to_image(vars->mlx,
			vars->parsing->so, &vars->parsing->so_texture.width,
			&vars->parsing->so_texture.height);
	vars->parsing->ea_texture.img->img = mlx_xpm_file_to_image(vars->mlx,
			vars->parsing->ea, &vars->parsing->ea_texture.width,
			&vars->parsing->ea_texture.height);
	vars->parsing->we_texture.img->img = mlx_xpm_file_to_image(vars->mlx,
			vars->parsing->we, &vars->parsing->we_texture.width,
			&vars->parsing->we_texture.height);
	vars->wp1->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol1.xpm",
			&vars->wp1->width, &vars->wp1->height);
	vars->wp2->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol2.xpm",
			&vars->wp2->width, &vars->wp2->height);
	vars->wp3->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol3.xpm",
			&vars->wp3->width, &vars->wp3->height);
	vars->wp4->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol4.xpm",
			&vars->wp4->width, &vars->wp4->height);
	vars->wp5->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol5.xpm",
			&vars->wp5->width, &vars->wp5->height);
	init_img_buffers(vars);
	init_weapons_buffers(vars);
}

void	update_fps(t_mlx *vars, char *tmp)
{
	static int		counter = 0;
	struct timeval	tv;
	static time_t	last_sec = 0;
	time_t			curtime;
	static char		*str = NULL;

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
		vars->last_fps_str = str;
	}
	counter++;
	if (str)
		mlx_string_put(vars->mlx, vars->win, 10, 20, 0xFFFFFF, str);
}

int	render_frame(t_mlx *vars)
{
	char	*tmp;

	tmp = NULL;
	update(vars);
	raycasting(vars);
	update_fps(vars, tmp);
	return (0);
}
