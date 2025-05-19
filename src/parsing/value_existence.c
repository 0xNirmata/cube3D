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

int	check_textures_orientation(t_parsing *data, char *line, int *data_infos)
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
