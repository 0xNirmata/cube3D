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

void render_crosshair(t_mlx *vars)
{
    int center_x = W_WIDTH / 2;
    int center_y = W_HEIGHT / 2;
    int size = 10; // taille des bras du crosshair en pixels
    int thickness = 1; // épaisseur des lignes
    unsigned int color = 0xFFFFFF; // blanc, format 0xRRGGBB

    // Ligne horizontale
    for (int dx = -size; dx <= size; dx++)
    {
        for (int t = 0; t < thickness; t++)
        {
            int x = center_x + dx;
            int y = center_y + t;
            if (x >= 0 && x < W_WIDTH && y >= 0 && y < W_HEIGHT)
                *(unsigned int *)(vars->walls->img_buff + y * vars->walls->line_len + x * (vars->walls->bpp / 8)) = color;
        }
    }

    // Ligne verticale
    for (int dy = -size; dy <= size; dy++)
    {
        for (int t = 0; t < thickness; t++)
        {
            int x = center_x + t;
            int y = center_y + dy;
            if (x >= 0 && x < W_WIDTH && y >= 0 && y < W_HEIGHT)
                *(unsigned int *)(vars->walls->img_buff + y * vars->walls->line_len + x * (vars->walls->bpp / 8)) = color;
        }
    }
}


void	render_weapon(t_mlx *vars)
{
	int				i;
	int				x;
	int				y;
	unsigned int	color;
	static int		frame_count = 0;

	check_weapon_frame(vars, &frame_count);
	y = 0;
	while (y < vars->cur_weapon->height)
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
		y++;
	}
	render_crosshair(vars);
}
