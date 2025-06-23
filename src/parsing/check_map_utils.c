#include "cube3D.h"

char	**alloc_biggest_line(char **tab, char c)
{
	int		i;
	int		count;
	int		tmp;
	char	**newtab;

	i = -1;
	count = 0;
	while (tab[++i])
	{
		tmp = ft_strlen(tab[i]);
		if (tmp > count)
			count = tmp;
	}
	tmp = -1;
	newtab = malloc(sizeof(char *) * (i + 3));
	while (++tmp < i + 2)
	{
		newtab[tmp] = malloc(sizeof(char) * (count + 2));
		if (!newtab[tmp])
			return (ft_freetab(newtab, 1), NULL);
		ft_memset(newtab[tmp], c, count + 1);
		newtab[tmp][count + 1] = '\0';
	}
	newtab[tmp] = NULL;
	return (newtab);
}

void	fill_new_map(char **newmap, char **oldmap)
{
	int	i;
	int	size;

	i = 1;
	size = 0;
	while (oldmap[size])
		size++;
	while (i < size + 1)
	{
		ft_memmove(newmap[i] + 1, oldmap[i - 1], ft_strlen(oldmap[i - 1]) - 1);
		i++;
	}
}

int	count_char(char **tab, char c)
{
	int	count;
	int	i;
	int	j;

	i = 0;
	count = 0;
	while (tab[i])
	{
		j = 0;
		while (tab[i][j])
		{
			if (tab[i][j] == c)
				count++;
			j++;
		}
		i++;
	}
	return (count);
}

int	is_str_num_player(char *str, t_parsing *data)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]) && str[i] != '\n')
		{
			if (str[i] == 'N' || str[i] == 'S' || str[i] == 'E' || str[i] == 'W'
				|| str[i] == ' ')
			{
				if (data->spawn_orientation != '\0' && str[i] != ' ')
				{
					printf(BRED "[ERROR] Found multiple player spawn!\n" RESET);
					return (0);
				}
				else if (str[i] != ' ')
					data->spawn_orientation = str[i];
			}
			else
				return (printf("[ERROR] illegal char inside map -> '%c'\n",
						str[i]), 0);
		}
		i++;
	}
	return (1);
}

int	check_char_in_map(char **tab)
{
	int	i;
	int	j;

	i = 0;
	while (tab[i])
	{
		j = 0;
		while (tab[i][j])
		{
			if (tab[i][j] != 'N' && tab[i][j] != 'S' && tab[i][j] != 'E'
				&& tab[i][j] != 'W' && tab[i][j] != '1' && tab[i][j] != '0'
				&& tab[i][j] != ' ' && tab[i][j] != '\n')
			{
				printf(BRED "[ERROR] FOUND INVALID CHAR INSIDE MAP!\n" RESET);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
