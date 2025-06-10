#include "cube3D.h"

static int	is_value_exist(char **data_str, char *line, int *data_infos,
		int iscf)
{
	if (*data_str != NULL)
	{
		printf(BRED "Multiple data occurence, aborting...\n" RESET);
		return (0);
	}
	if (!iscf)
		*data_str = ft_strtrim(line + 3, "\n");
	else
		*data_str = ft_strtrim(line + 2, "\n");
	*data_infos += 1;
	return (1);
}

static int	check_cf_color(t_parsing *data, char *line, int *data_infos)
{
	if (ft_strncmp(line, "F ", 2) == 0)
		return (is_value_exist(&data->f, line, data_infos, 1));
	if (ft_strncmp(line, "C ", 2) == 0)
		return (is_value_exist(&data->c, line, data_infos, 1));
	return (1);
}

int	check_textures_orientation(t_parsing *data, char *line, int *data_infos)
{
	if (ft_strncmp(line, "NO ", 3) == 0)
		return (is_value_exist(&data->no, line, data_infos, 0));
	if (ft_strncmp(line, "SO ", 3) == 0)
		return (is_value_exist(&data->so, line, data_infos, 0));
	if (ft_strncmp(line, "WE ", 3) == 0)
		return (is_value_exist(&data->we, line, data_infos, 0));
	if (ft_strncmp(line, "EA ", 3) == 0)
		return (is_value_exist(&data->ea, line, data_infos, 0));
	return (check_cf_color(data, line, data_infos));
}
