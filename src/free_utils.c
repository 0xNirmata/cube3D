#include "cube3D.h"

void	free_color_list(t_color **lst)
{
	t_color	*tmp;

	tmp = *lst;
	while (tmp)
	{
		tmp = (*lst)->next;
		free((*lst)->letters);
		free(*lst);
		*lst = tmp;
	}
}

void	free_img(t_mlx *vars, t_img *img)
{
	if (img && img->img)
		mlx_destroy_image(vars->mlx, img->img);
	if (img != NULL)
		free(img);
}

void	tmp_free(t_mlx *vars)
{
	if (vars->ray != NULL)
		free(vars->ray);
	if (vars->player != NULL)
		free(vars->player);
	if (vars->keys != NULL)
		free(vars->keys);
}

void	free_all(t_mlx *vars)
{
	if (vars->walls != NULL)
		free_img(vars, vars->walls);
	if (vars->wp1 != NULL)
		free_img(vars, vars->wp1);
	if (vars->wp2 != NULL)
		free_img(vars, vars->wp2);
	if (vars->wp3 != NULL)
		free_img(vars, vars->wp3);
	if (vars->wp4 != NULL)
		free_img(vars, vars->wp4);
	if (vars->wp5 != NULL)
		free_img(vars, vars->wp5);
	if (vars->parsing->no_texture.img != NULL)
		free_img(vars, vars->parsing->no_texture.img);
	if (vars->parsing->so_texture.img != NULL)
		free_img(vars, vars->parsing->so_texture.img);
	if (vars->parsing->ea_texture.img != NULL)
		free_img(vars, vars->parsing->ea_texture.img);
	if (vars->parsing->we_texture.img != NULL)
		free_img(vars, vars->parsing->we_texture.img);
	tmp_free(vars);
	if (vars->last_fps_str)
		free(vars->last_fps_str);
	printf("Fin de jeu\n");
}

void	free_all_mlx_fail(t_mlx *vars)
{
	if (vars->walls != NULL)
		free(vars->walls);
	if (vars->wp1 != NULL)
		free(vars->wp1);
	if (vars->wp2 != NULL)
		free(vars->wp2);
	if (vars->wp3 != NULL)
		free(vars->wp3);
	if (vars->wp4 != NULL)
		free(vars->wp4);
	if (vars->wp5 != NULL)
		free(vars->wp5);
	if (vars->parsing->no_texture.img != NULL)
		free(vars->parsing->no_texture.img);
	if (vars->parsing->so_texture.img != NULL)
		free(vars->parsing->so_texture.img);
	if (vars->parsing->ea_texture.img != NULL)
		free(vars->parsing->ea_texture.img);
	if (vars->parsing->we_texture.img != NULL)
		free(vars->parsing->we_texture.img);
	tmp_free(vars);
	if (vars->last_fps_str)
		free(vars->last_fps_str);
}
