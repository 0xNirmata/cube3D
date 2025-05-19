#include "cube3D.h"

static int	is_value_exist(char **data_str, char *line, int *data_infos)
{
	if (*data_str != NULL)
	{
		printf(BRED "Multiple data occurence, aborting...\n" RESET);
		return (0);
	}
	*data_str = ft_strdup(line);
	*data_infos += 1;
	return (1);
}

static int	check_cf_color(t_parsing *data, char *line, int *data_infos)
{
	if (ft_strncmp(line, "F ", 2) == 0)
		return (is_value_exist(&data->F, line, data_infos));
	if (ft_strncmp(line, "C ", 2) == 0)
		return (is_value_exist(&data->C, line, data_infos));
	return (1);
}

static int	check_textures_orientation(t_parsing *data, char *line,
		int *data_infos)
{
	if (ft_strncmp(line, "NO ", 3) == 0)
		return (is_value_exist(&data->NO, line, data_infos));
	if (ft_strncmp(line, "SO ", 3) == 0)
		return (is_value_exist(&data->SO, line, data_infos));
	if (ft_strncmp(line, "WE ", 3) == 0)
		return (is_value_exist(&data->WE, line, data_infos));
	if (ft_strncmp(line, "EA ", 3) == 0)
		return (is_value_exist(&data->EA, line, data_infos));
	return (check_cf_color(data, line, data_infos));
}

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
	return (ft_lstclear(&list, free), 0);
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
				line = get_next_line(file);
			}
		}
		if (data_infos == 6 && check_empty_line(line))
			stop = 1;
		if (list->content == NULL)
			list->content = line;
		else
			ft_lstadd_back(&list, ft_lstnew(line));
	}
	else
	{
		free(line);
		return (0);
	}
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
	t_list	*list;
	char	*line;
	int		data_infos;
	int		i;
	int		value;

	list = ft_lstnew(NULL);
	i = 0;
	data_infos = 0;
	while (1)
	{
		line = get_next_line(file);
		value = check_line(line, list, data_infos, file);
		if (!value)
			continue ;
		if (value == 2)
			break ;
		if (!check_textures_orientation(data, line, &data_infos))
			return (0);
		if (data_infos < 6)
			i++;
	}
	if (data_infos != 6)
		return (printf(BRED "[ERROR] some datas are missing !\n" RESET), 0);
	return (fill_map(data, list, i + 1), 1);
}
