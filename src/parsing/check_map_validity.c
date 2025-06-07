#include "cube3D.h"

static void	dfs(char **tab, int x, int y, int *tab_size)
{
	if (x < 0 || y < 0 || y >= tab_size[1] || x >= tab_size[0]
		|| tab[y][x] == '1' || tab[y][x] == 'v')
		return ;
	tab[y][x] = 'v';
	if (x - 1 >= 0)
		dfs(tab, x - 1, y, tab_size);
	if (x + 1 <= tab_size[0])
		dfs(tab, x + 1, y, tab_size);
	if (y - 1 >= 0)
		dfs(tab, x, y - 1, tab_size);
	if (y + 1 <= tab_size[1])
		dfs(tab, x, y + 1, tab_size);
	return ;
}

static void	find_player_pos(char **map, int *coords)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
			{
				coords[0] = j;
				coords[1] = i;
				return ;
			}
			j++;
		}
		i++;
	}
}

static void	find_tab_size(char **map, int *size)
{
	int	i;

	i = 0;
	while (map[i])
		i++;
	size[1] = i;
	size[0] = ft_strlen(map[0]);
}

static int	flood_fill(t_parsing *data)
{
	int		nine_count;
	int		size[2];
	int		coords[2];
	char	**tab;

	tab = alloc_biggest_line(data->map, '9');
	fill_new_map(tab, data->map);
	nine_count = count_char(tab, '9');
	find_player_pos(tab, coords);
	find_tab_size(tab, size);
	dfs(tab, coords[0], coords[1], size);
	if (nine_count != count_char(tab, '9'))
	{
		ft_freetab(tab, 1);
		printf(BRED "Map is open !\n" RESET);
		return (0);
	}
	ft_freetab(tab, 1);
	return (1);
}

int	check_map_content(t_parsing *data)
{
	int	i;

	i = 0;
	while (data->map[i])
	{
		if (!check_empty_line(data->map[i]))
		{
			printf(BRED "[ERROR] Found empty line inside map!\n" RESET);
			return (0);
		}
		if (!is_str_num_player(data->map[i], data))
			return (0);
		i++;
	}
	if (!check_char_in_map(data->map))
		return (0);
	if (data->spawn_orientation == '\0')
	{
		printf("No player spawn !\n");
		return (0);
	}
	return (flood_fill(data));
}
