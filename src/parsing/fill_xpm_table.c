#include "cube3D.h"

// void	printlist(t_list *list)
// {
// 	t_list	*tmp;

// 	tmp = list;
// 	while (tmp)
// 	{
// 		printf("%s", (char *)tmp->content);
// 		tmp = tmp->next;
// 	}
// }

void	create_color_tab(t_list *list, t_texture *tex)
{
	t_list	*tmp;
	int		y;
	char	*buffer;

	tmp = list;
	y = 0;
	while (tmp)
	{
		buffer = (char *)tmp->content;
		if (ft_strlen(buffer) >= (size_t)(tex->cpp * 128))
		{
			split_every_cpp(buffer, tex, y);
			y++;
		}
		tmp = tmp->next;
	}
}

t_color	*color_new(char *letters, unsigned long hex_value)
{
	t_color	*container;

	container = (t_color *)malloc(sizeof(t_color));
	if (!container)
		return (0);
	container->letters = letters;
	container->hex_value = hex_value;
	container->next = NULL;
	return (container);
}

void	manage_temporary_struct(t_texture *tex, t_list *tmp)
{
	t_color			*new_color;
	unsigned long	hex;

	while (tmp)
	{
		if (ft_strncmp((char *)tmp->content + 1 + tex->cpp, " c #", 4) == 0)
		{
			hex = str_to_ulong((char *)tmp->content + 1 + tex->cpp + 4,
					"0123456789ABCDEF");
			if (!tex->pixel_color)
			{
				new_color = color_new(ft_substr((char *)tmp->content, 1,
							tex->cpp), hex);
				tex->pixel_color = new_color;
			}
			else
			{
				new_color->next = color_new(ft_substr((char *)tmp->content, 1,
							tex->cpp), hex);
				new_color = new_color->next;
			}
		}
		tmp = tmp->next;
	}
}

int	fill_color_struct(t_list *list, t_texture *tex)
{
	t_list	*tmp;

	tmp = list;
	if (!list || !fill_xpm_infos(tmp, tex))
		return (0);
	manage_temporary_struct(tex, tmp);
	create_color_tab(list, tex);
	ft_lstclear(&list, free);
	free_color_list(&tex->pixel_color);
	return (1);
}

int	fill_colors_table(int fd, t_texture *tex, char *path)
{
	char	*line;
	t_list	*list;

	list = NULL;
	if (fd < 0 || !check_file_extension(path, ".xpm"))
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
