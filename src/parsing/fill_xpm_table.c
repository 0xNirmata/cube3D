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

int	fill_color_struct(t_list *list, t_texture *tex)
{
	t_list	*tmp;
	t_color	*clr_ptr;
	t_color	*new_color;
	char *letters;
	unsigned long hex;

	clr_ptr = NULL;
	tmp = list;
	if (!list || !fill_xpm_infos(tmp, tex))
		return (0);
	clr_ptr = color_new(NULL, 0);
	while (tmp)
	{
		if (ft_strncmp((char *)tmp->content + 1 + tex->cpp, " c #", 4) == 0)
		{
			letters = ft_substr((char *)tmp->content, 1, tex->cpp);
			hex = str_to_ulong((char *)tmp->content + 1 + tex->cpp + 4, "0123456789ABCDEF");
			new_color = color_new(letters, hex);
			if (!tex->pixel_color)
				tex->pixel_color = new_color;
			else
				clr_ptr->next = new_color;
			clr_ptr = new_color;
		}
		tmp = tmp->next;
	}
	create_color_tab(list, tex);
	ft_lstclear(&list, free);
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
