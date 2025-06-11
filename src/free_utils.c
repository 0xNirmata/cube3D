#include "cube3D.h"

void	free_color_list(t_color **lst)
{
	t_color *tmp;

	tmp = *lst;
	while (tmp)
	{
		tmp = (*lst)->next;
		free((*lst)->letters);
		free(*lst);
		*lst = tmp;
	}
}

void	free_all(t_mlx *vars)
{
	mlx_destroy_image(vars->mlx, vars->walls->img);
	free(vars->walls);
	mlx_destroy_image(vars->mlx, vars->wp1->img);
	free(vars->wp1);
	mlx_destroy_image(vars->mlx, vars->wp2->img);
	free(vars->wp2);
	mlx_destroy_image(vars->mlx, vars->wp3->img);
	free(vars->wp3);
	mlx_destroy_image(vars->mlx, vars->wp4->img);
	free(vars->wp4);
	mlx_destroy_image(vars->mlx, vars->wp5->img);
	free(vars->wp5);
	mlx_destroy_image(vars->mlx, vars->parsing->no_texture.img->img);
	free(vars->parsing->no_texture.img);
	mlx_destroy_image(vars->mlx, vars->parsing->so_texture.img->img);
	free(vars->parsing->so_texture.img);
	mlx_destroy_image(vars->mlx, vars->parsing->ea_texture.img->img);
	free(vars->parsing->ea_texture.img);
	mlx_destroy_image(vars->mlx, vars->parsing->we_texture.img->img);
	free(vars->parsing->we_texture.img);
	free(vars->ray);
	free(vars->player);
	free(vars->keys);
	if (vars->last_fps_str)
		free(vars->last_fps_str);
}
