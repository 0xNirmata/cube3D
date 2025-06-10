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
	if (data->no)
		free(data->no);
	if (data->so)
		free(data->so);
	if (data->ea)
		free(data->ea);
	if (data->we)
		free(data->we);
	if (data->c)
		free(data->c);
	if (data->f)
		free(data->f);
	if (data->map)
		ft_freetab(data->map, 1);
	if (data->list)
		ft_lstclear(&data->list, free);
	free(data);
}
