#include "cube3D.h"

void	fill_background(t_mlx *vars)
{
	vars->parsing->no_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->no, &vars->parsing->no_texture.width, &vars->parsing->no_texture.height);
	vars->parsing->so_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->so, &vars->parsing->so_texture.width, &vars->parsing->so_texture.height);
	vars->parsing->ea_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->ea, &vars->parsing->ea_texture.width, &vars->parsing->ea_texture.height);
	vars->parsing->we_texture.img->img = mlx_xpm_file_to_image(vars->mlx, vars->parsing->we, &vars->parsing->we_texture.width, &vars->parsing->we_texture.height);

	vars->parsing->no_texture.img->img_buff = mlx_get_data_addr(vars->parsing->no_texture.img->img, &vars->parsing->no_texture.img->bpp, &vars->parsing->no_texture.img->line_len, &vars->parsing->no_texture.img->endian);
	vars->parsing->so_texture.img->img_buff = mlx_get_data_addr(vars->parsing->so_texture.img->img, &vars->parsing->so_texture.img->bpp, &vars->parsing->so_texture.img->line_len, &vars->parsing->so_texture.img->endian);
	vars->parsing->ea_texture.img->img_buff = mlx_get_data_addr(vars->parsing->ea_texture.img->img, &vars->parsing->ea_texture.img->bpp, &vars->parsing->ea_texture.img->line_len, &vars->parsing->ea_texture.img->endian);
	vars->parsing->we_texture.img->img_buff = mlx_get_data_addr(vars->parsing->we_texture.img->img, &vars->parsing->we_texture.img->bpp, &vars->parsing->we_texture.img->line_len, &vars->parsing->we_texture.img->endian);

	vars->weapon1->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol1.xpm", &vars->weapon1->width, &vars->weapon1->height);
	vars->weapon1->img_buff = mlx_get_data_addr(vars->weapon1->img, &vars->weapon1->bpp, &vars->weapon1->line_len, &vars->weapon1->endian);

	vars->weapon2->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol2.xpm", &vars->weapon2->width, &vars->weapon2->height);
	vars->weapon2->img_buff = mlx_get_data_addr(vars->weapon2->img, &vars->weapon2->bpp, &vars->weapon2->line_len, &vars->weapon2->endian);

	vars->weapon3->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol3.xpm", &vars->weapon3->width, &vars->weapon3->height);
	vars->weapon3->img_buff = mlx_get_data_addr(vars->weapon3->img, &vars->weapon3->bpp, &vars->weapon3->line_len, &vars->weapon3->endian);

	vars->weapon4->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol4.xpm", &vars->weapon4->width, &vars->weapon4->height);
	vars->weapon4->img_buff = mlx_get_data_addr(vars->weapon4->img, &vars->weapon4->bpp, &vars->weapon4->line_len, &vars->weapon4->endian);

	vars->weapon5->img = mlx_xpm_file_to_image(vars->mlx, "./textures/pistol5.xpm", &vars->weapon5->width, &vars->weapon5->height);
	vars->weapon5->img_buff = mlx_get_data_addr(vars->weapon5->img, &vars->weapon5->bpp, &vars->weapon5->line_len, &vars->weapon5->endian);
}

void	render_weapon(t_mlx *vars)
{
	int i;
	int x;
	int y;
	unsigned int color;
	static int frame_count = 0;

	y = 0;
	if (vars->weapon_frame_id != -1)
	{
		if (vars->weapon_frame_id == 2)
			vars->cur_weapon = vars->weapon2;
		if (vars->weapon_frame_id == 3)
			vars->cur_weapon = vars->weapon3;
		if (vars->weapon_frame_id == 4)
			vars->cur_weapon = vars->weapon4;
		if (vars->weapon_frame_id == 5)
			vars->cur_weapon = vars->weapon5;
		frame_count++;
		if (frame_count > 3)
		{
			frame_count = 0;
			vars->weapon_frame_id += 1;
		}
		if (vars->weapon_frame_id > 5)
		{
			vars->cur_weapon = vars->weapon1;
			vars->weapon_frame_id = -1;
			frame_count = 0;
		}
	}
	else
		vars->cur_weapon = vars->weapon1;
	while (y < vars->cur_weapon->height)
	{
		x = 0;
		while (x < vars->cur_weapon->width)
		{
			i = y * vars->cur_weapon->line_len + x * (vars->cur_weapon->bpp / 8);
			color = *(unsigned int *)(vars->cur_weapon->img_buff + i);
			if (color != 0x000000)
				*(unsigned int *)(vars->walls->img_buff + (y + W_HEIGHT - vars->cur_weapon->height) * vars->walls->line_len + (x + W_WIDTH - vars->cur_weapon->width + 50) * (vars->walls->bpp / 8)) = color;
			x++;
		}
		y++;
	}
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
	raycasting(vars);
	mlx_string_put(vars->mlx, vars->win, 10, 20, 0xFFFFFF, str);
	return (0);
}

