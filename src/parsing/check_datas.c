#include "cube3D.h"

static int	check_textures_files(t_parsing *data)
{
	int		fd;
	char	*tab[5];

	tab[0] = ft_strtrim(data->no + 3, "\n");
	fd = open(tab[0], O_RDONLY);
	if (fd == -1 || !fill_colors_table(fd, &data->no_texture))
		return (perror("[NO TEXTURE]"), 0);
	close(fd);
	tab[1] = ft_strtrim(data->so + 3, "\n");
	fd = open(tab[1], O_RDONLY);
	if (fd == -1 || !fill_colors_table(fd, &data->no_texture))
		return (perror("[SO TEXTURE]"), 0);
	close(fd);
	tab[2] = ft_strtrim(data->ea + 3, "\n");
	fd = open(tab[2], O_RDONLY);
	if (fd == -1 || !fill_colors_table(fd, &data->no_texture))
		return (perror("[EA TEXTURE]"), 0);
	close(fd);
	tab[3] = ft_strtrim(data->we + 3, "\n");
	fd = open(tab[3], O_RDONLY);
	if (fd == -1 || !fill_colors_table(fd, &data->no_texture))
		return (perror("[WE TEXTURE]"), 0);
	close(fd);
	tab[4] = NULL;
	return (ft_freetab(tab, 0), 1);
}

void	printtab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		printf("tab = %s\n", tab[i]);
		i++;
	}
}

static int	check_fc_colors(t_parsing *data)
{
	char	**splitted_f;
	char	**splitted_c;

	splitted_f = ft_split(data->f + 2, ',');
	if (!is_valid_color_tab(splitted_f))
		return (ft_freetab(splitted_f, 1), 0);
	data->f_color = rgb_to_hex(ft_atoi(splitted_f[0]), ft_atoi(splitted_f[1]),
			ft_atoi(splitted_f[2]));
	ft_freetab(splitted_f, 1);
	splitted_c = ft_split(data->c + 2, ',');
	if (!is_valid_color_tab(splitted_c))
		return (ft_freetab(splitted_c, 1), 0);
	data->c_color = rgb_to_hex(ft_atoi(splitted_c[0]), ft_atoi(splitted_c[1]),
			ft_atoi(splitted_c[2]));
	ft_freetab(splitted_c, 1);
	return (1);
}

int	check_datas(t_parsing *data)
{
	if (!check_textures_files(data))
	{
		printf("texture files are invalid\n");
		return (0);
	}
	if (!check_fc_colors(data))
		return (0);
	return (1);
}
