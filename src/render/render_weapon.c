#include "cube3D.h"

static void	check_weapon_frame(t_mlx *vars, int *frame_count)
{
	if (vars->weapon_frame_id != -1)
	{
		if (vars->weapon_frame_id == 2)
			vars->cur_weapon = vars->wp2;
		if (vars->weapon_frame_id == 3)
			vars->cur_weapon = vars->wp3;
		if (vars->weapon_frame_id == 4)
			vars->cur_weapon = vars->wp4;
		if (vars->weapon_frame_id == 5)
			vars->cur_weapon = vars->wp5;
		*frame_count += 1;
		if (*frame_count > 3)
		{
			*frame_count = 0;
			vars->weapon_frame_id += 1;
		}
		if (vars->weapon_frame_id > 5)
		{
			vars->cur_weapon = vars->wp1;
			vars->weapon_frame_id = -1;
			*frame_count = 0;
		}
	}
	else
		vars->cur_weapon = vars->wp1;
}

void	draw_horizontal_crosshair(t_mlx *vars)
{
	int				x;
	int				y;
	unsigned int	color;

	y = 0;
	color = 0x0FFFFFFFF;
	while (y < 3)
	{
		x = 0;
		while (x < 30)
		{
			*(unsigned int *)(vars->walls->img_buff + ((y + W_HEIGHT / 2) - 15)
					* vars->walls->line_len + ((x + W_WIDTH / 2) - 17)
					* (vars->walls->bpp / 8)) = color;
			x++;
		}
		y++;
	}
}

void	render_crosshair(t_mlx *vars)
{
	int				x;
	int				y;
	unsigned int	color;

	y = 0;
	color = 0x0FFFFFFFF;
	while (y < 30)
	{
		x = 0;
		while (x < 3)
		{
			*(unsigned int *)(vars->walls->img_buff + ((y + W_HEIGHT / 2) - 30)
					* vars->walls->line_len + ((x + W_WIDTH / 2) - 3)
					* (vars->walls->bpp / 8)) = color;
			x++;
		}
		y++;
	}
	draw_horizontal_crosshair(vars);
}

void	render_weapon(t_mlx *vars)
{
	int				i;
	int				x;
	int				y;
	unsigned int	color;
	static int		frame_count = 0;

	check_weapon_frame(vars, &frame_count);
	y = -1;
	while (++y < vars->cur_weapon->height)
	{
		x = 0;
		while (x < vars->cur_weapon->width)
		{
			i = y * vars->cur_weapon->line_len + x * (vars->cur_weapon->bpp
					/ 8);
			color = *(unsigned int *)(vars->cur_weapon->img_buff + i);
			if (color != 0x000000)
				*(unsigned int *)(vars->walls->img_buff + (y + W_HEIGHT
							- vars->cur_weapon->height) * vars->walls->line_len
						+ (x + W_WIDTH - vars->cur_weapon->width + 50)
						* (vars->walls->bpp / 8)) = color;
			x++;
		}
	}
	render_crosshair(vars);
}
