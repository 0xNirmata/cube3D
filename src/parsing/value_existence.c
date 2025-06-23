#include "cube3D.h"

static int	is_value_exist(char **data_str, char *line, int *data_infos)
{
	if (*data_str != NULL)
	{
		printf(BRED "[ERROR] Multiple data occurence, aborting...\n" RESET);
		return (0);
	}
	line[ft_strlen(line) - 1] = '\0';
	*data_str = line;
	*data_infos += 1;
	return (1);
}

static char	*join_tab_into_str(char **tab)
{
	char	*str;
	int		size;
	int		i;
	int		j;

	i = 0;
	size = 0;
	while (tab[++i])
		size += ft_strlen(tab[i]);
	str = malloc(sizeof(char) * (size + 1));
	if (!str)
		return (NULL);
	str[size] = '\0';
	i = 0;
	j = 0;
	while (tab[++i])
	{
		size = 0;
		while (tab[i] && tab[i][size])
		{
			str[j++] = tab[i][size];
			size++;
		}
	}
	return (str);
}

static int	check_cf_color(t_parsing *data, int *data_infos, char *str,
		char *first_arg)
{
	if (!str)
		return (1);
	if (ft_strcmp(first_arg, "F") == 0)
		return (is_value_exist(&data->f, str, data_infos));
	if (ft_strcmp(first_arg, "C") == 0)
		return (is_value_exist(&data->c, str, data_infos));
	free(str);
	return (1);
}

int	check_textures_orientation(t_parsing *data, char **tab, int *data_infos)
{
	if (ft_strncmp(tab[0], "NO", 2) == 0)
		return (is_value_exist(&data->no, ft_strdup(tab[1]), data_infos));
	if (ft_strncmp(tab[0], "SO", 2) == 0)
		return (is_value_exist(&data->so, ft_strdup(tab[1]), data_infos));
	if (ft_strncmp(tab[0], "WE", 2) == 0)
		return (is_value_exist(&data->we, ft_strdup(tab[1]), data_infos));
	if (ft_strncmp(tab[0], "EA", 2) == 0)
		return (is_value_exist(&data->ea, ft_strdup(tab[1]), data_infos));
	return (0);
}

int	split_values(t_parsing *data, char *line, int *data_infos)
{
	char	**splitted;
	char	*str;
	int		ret;
	int		size;

	splitted = ft_split(line, ' ');
	size = tab_size(splitted);
	if (size == 2)
	{
		ret = check_textures_orientation(data, splitted, data_infos);
		if (ret == 0)
		{
			str = join_tab_into_str(splitted);
			ret = check_cf_color(data, data_infos, str, splitted[0]);
		}
		ft_freetab(splitted, 1);
		return (ret);
	}
	else
	{
		str = join_tab_into_str(splitted);
		ret = check_cf_color(data, data_infos, str, splitted[0]);
		return (ft_freetab(splitted, 1), ret);
	}
	return (0);
}
