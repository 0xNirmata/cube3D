#include "cube3D.h"

int	is_str_num(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]) && str[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	tab_size(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		i++;
	}
	return (i);
}

int	is_valid_color_tab(char **tab)
{
	int	i;
	int	value;
	printf("came here %d\n", tab_size(tab));

	if (tab_size(tab) != 3)
		return (0);

	i = 0;
	while (tab[i])
	{
		if (!is_str_num(tab[i]))
		{
			return (0);
		}
		value = ft_atoi(tab[i]);
		if (value < 0 || value > 255)
		{
			printf(BRED "RGB value must be > 0 and < 255!\n" RESET);
			return (0);
		}
		i++;
	}
	return (1);
}

void	define_map_borders(t_parsing *data)
{
	int i;
	
	i = 0;
	while (data->map[i])
	{
		i++;
	}
	data->map_width = ft_strlen(data->map[0]);
	data->map_height = i;
}
