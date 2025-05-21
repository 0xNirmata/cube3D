#include "cube3D.h"

void	print_datas(t_parsing *data)
{
	int	i;

	printf("NO -> %s", data->NO);
	printf("SO -> %s", data->SO);
	printf("EA -> %s", data->EA);
	printf("WE -> %s", data->WE);
	printf("F -> %s", data->F);
	printf("C -> %s", data->C);
	i = 0;
	while (data->map[i])
	{
		printf("%s", data->map[i]);
		i++;
	}
}

void	init_datas(t_parsing *data)
{
	data->NO = NULL;
	data->WE = NULL;
	data->SO = NULL;
	data->EA = NULL;
	data->map = NULL;
	data->spawn_orientation = '\0';
	data->C = NULL;
	data->F = NULL;
}

static int	open_map_file(t_parsing *data, char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		printf(BRED "[MAP FILE]: %s\n" RESET, strerror(errno));
		return (0);
	}
	if (!fill_datas(data, fd))
		return (0);
	close(fd);
	return (1);
}

int	check_file_extension(char *str)
{
	char	*loc;

	loc = ft_strrchr(str, '.');
	if (!loc)
		return (0);
	if (ft_strcmp(loc, ".cub") == 0)
		return (1);
	return (0);
}

int	verify_parsing(int argc, char **argv, t_parsing *data)
{
	init_datas(data);
	if (argc != 2)
	{
		printf(BRED "[ERROR] usage: ./Cube3D maps/test.cub\n" RESET);
		return (0);
	}
	if (!check_file_extension(argv[1]))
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
		printf(BRED "INVALID MAP !" RESET);
		return (0);
	}
	return (1);
}
