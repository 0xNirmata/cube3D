#include "cube3D.h"

void	printlist(t_list *list)
{
	t_list	*tmp;

	tmp = list;
	while (tmp)
	{
		printf("%s", (char *)tmp->content);
		tmp = tmp->next;
	}
}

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
	if (i-1 != 4)
		return (ft_freetab(splited, 1), 0);
	tex->width = ft_atoi(splited[0]);
	tex->height = ft_atoi(splited[1]);
	tex->cpp = ft_atoi(splited[3]);
	return (ft_freetab(splited, 1), 1);
}

int	fill_color_struct(t_list *list, t_texture *tex)
{
	t_list	*tmp;

	tmp = list;
	if (!list || !fill_xpm_infos(tmp, tex))
		return (0);

	if (!tex->pixel_color.letters)
		return (0);

	printf("\n\n NEW TEXTURE LOADED cpp = %d!\n\n", tex->cpp);
	while (tmp)
	{
		if (ft_strncmp((char *)tmp->content + 1 + tex->cpp, " c #", 4) == 0)
		{
			tex->pixel_color.letters = ft_substr(((char *)tmp->content), 1,
					tex->cpp);
			tex->pixel_color.hex_value = str_to_ulong((char *)tmp->content + 1
					+ tex->cpp + 4, "0123456789ABCDEF");
			printf("letters -> %s\nhex value -> %u\n",
				tex->pixel_color.letters, tex->pixel_color.hex_value);
		}
		tmp = tmp->next;
	}
	return (1);
}

int	fill_colors_table(int fd, t_texture *tex)
{
	char	*line;
	t_list	*list;

	list = NULL;
	if (fd < 0)
		return (0);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (ft_strchr(line, '"') == NULL)
		{
			free(line);
			continue ;
		}
		if (!list)
			list = ft_lstnew(line);
		else
			ft_lstadd_back(&list, ft_lstnew(line));
	}
	return (fill_color_struct(list, tex));
}
