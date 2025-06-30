#include "cube3D.h"

// void	print_datas(t_parsing *data)
// {
// 	int	i;

// 	printf("NO -> %s", data->no);
// 	printf("SO -> %s", data->so);
// 	printf("EA -> %s", data->ea);
// 	printf("WE -> %s", data->we);
// 	printf("F -> %s", data->f);
// 	printf("C -> %s", data->c);
// 	i = 0;
// 	while (data->map[i])
// 	{
// 		printf("%s", data->map[i]);
// 		i++;
// 	}
// 	printf("\n");
// }

int	check_file_extension(char *str, char *ext)
{
	char	*loc;

	loc = ft_strrchr(str, '.');
	if (!loc)
		return (0);
	if (ft_strcmp(loc, ext) == 0)
		return (1);
	return (0);
}

void	init_datas(t_parsing *data)
{
	data->no_texture.pixel_color = NULL;
	data->so_texture.pixel_color = NULL;
	data->ea_texture.pixel_color = NULL;
	data->we_texture.pixel_color = NULL;
	data->no = NULL;
	data->we = NULL;
	data->so = NULL;
	data->ea = NULL;
	data->map = NULL;
	data->spawn_orientation = '\0';
	data->c = NULL;
	data->f = NULL;
	data->list = NULL;
}

static int	open_map_file(t_parsing *data, char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		printf(BRED "[ERROR MAP FILE]: %s\n" RESET, strerror(errno));
		return (0);
	}
	if (!fill_datas(data, fd, 0))
	{
		printf(BRED "[ERROR] Invalid stuff inside parsing !\n" RESET);
		return (0);
	}
	close(fd);
	return (1);
}

int	verify_parsing(int argc, char **argv, t_parsing *data)
{
	init_datas(data);
	if (argc != 2)
	{
		printf(BRED "[ERROR] usage: ./Cube3D maps/test.cub\n" RESET);
		return (0);
	}
	if (!check_file_extension(argv[1], ".cub"))
	{
		printf(BRED "[ERROR] Map file must be have a .cub extension\n" RESET);
		return (0);
	}
	if (!open_map_file(data, argv[1]))
		return (0);
	if (!check_datas(data))
	{
		printf(BRED "[ERROR] Map has invalid datas!\n" RESET);
		return (0);
	}
	if (!check_map_content(data))
	{
		printf(BRED "[ERROR] INVALID MAP !\n" RESET);
		return (0);
	}
	return (1);
}
