#include "cube3D.h"

static int	check_empty_line(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\n')
			return (1);
		i++;
	}
	return (0);
}

static int	fill_map(t_parsing *data, t_list *list, int pos)
{
	int		i;
	t_list	*tmp;

	tmp = list;
	i = -1;
	while (++i != pos && tmp)
		tmp = tmp->next;
	i = ft_lstsize(list);
	data->map = (char **)malloc(sizeof(char *) * (i - pos + 1));
	i = -1;
	while (tmp)
	{
		data->map[++i] = ft_strdup((char *)tmp->content);
		tmp = tmp->next;
	}
	data->map[i + 1] = NULL;
	ft_lstclear(&list, free);
	data->list = NULL;
	return (0);
}

int	check_line(char *line, t_list *list, int data_infos, int file)
{
	static int	stop = 0;

	if (!line)
		return (2);
	if (check_empty_line(line) || data_infos == 6)
	{
		if (data_infos == 6 && !stop)
		{
			while (!check_empty_line(line))
			{
				free(line);
				line = get_next_line(file);
			}
			stop = 1;
			return (ft_lstadd_back(&list, ft_lstnew(line)), 0);
		}
		if (list->content == NULL)
			list->content = line;
		else
			ft_lstadd_back(&list, ft_lstnew(line));
	}
	else
		return (free(line), 0);
	return (1);
}

// void printlist(t_list *list)
// {
//     t_list *tmp = list;

//     while (tmp)
//     {
//         printf("%s", (char *)tmp->content);
//         tmp = tmp->next;
//     }
// }

int	fill_datas(t_parsing *data, int file)
{
	char	*line;
	int		data_infos;
	int		i;
	int		value;

	data->list = ft_lstnew(NULL);
	i = 0;
	data_infos = 0;
	while (1)
	{
		line = get_next_line(file);
		value = check_line(line, data->list, data_infos, file);
		if (!value)
			continue ;
		if (value == 2 || !line)
			break ;
		if (!check_textures_orientation(data, line, &data_infos))
			return (0);
		if (data_infos < 6)
			i++;
	}
	if (data_infos != 6)
		return (printf(BRED "[ERROR] some datas are missing !\n" RESET), 0);
	return (fill_map(data, data->list, i + 1), 1);
}
