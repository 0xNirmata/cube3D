#include "cube3D.h"

int	fill_xpm_infos(t_list *list, t_texture *tex)
{
	char	**splited;
	int		i;

	splited = ft_split((char *)list->content + 1, ' ');
	i = 0;
	while (splited[i])
	{
		if (!is_str_num(splited[i]) && splited[i + 1] != NULL)
			return (ft_freetab(splited, 1), 0);
		i++;
	}
	if (i - 1 != 4)
		return (ft_freetab(splited, 1), 0);
	tex->width = ft_atoi(splited[0]);
	tex->height = ft_atoi(splited[1]);
	tex->cpp = ft_atoi(splited[3]);
	return (ft_freetab(splited, 1), 1);
}

void	split_every_cpp(char *str, t_texture *tex, int y)
{
	int		i;
	int		pos;
	char	*hex;
	t_color	*tmp;

	i = 1;
	pos = 0;
	while (i < (tex->cpp * 128) + 1)
	{
		tmp = tex->pixel_color;
		hex = ft_substr(str + i, 0, tex->cpp);
		while (tmp)
		{
			if (ft_strcmp(tmp->letters, hex) == 0)
			{
				tex->colors_hex_tab[y][pos] = tmp->hex_value;
				pos++;
				break ;
			}
			tmp = tmp->next;
		}
		free(hex);
		i += tex->cpp;
	}
}
