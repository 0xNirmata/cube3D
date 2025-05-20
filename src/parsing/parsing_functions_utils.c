#include "cube3D.h"

char	**ft_freetab(char **tab, int is_malloc)
{
	size_t	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	if (is_malloc)
		free(tab);
	tab = NULL;
	return (tab);
}

void	free_parsing(t_parsing *data)
{
	free(data->no);
	free(data->so);
	free(data->ea);
	free(data->we);
	free(data->c);
	free(data->f);
	free(data->spawn_orientation);
	if (data->map)
		ft_freetab(data->map, 1);
	if (data->list)
		ft_lstclear(&data->list, free);
}
