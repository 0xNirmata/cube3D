#include "cube3D.h"

static char	**ft_freetab(char **tab)
{
	size_t	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	tab = NULL;
	return (tab);
}

static int check_textures_files(t_parsing *data)
{
    int fd;
    
    fd = open(ft_strtrim(data->NO + 3, "\n"), O_RDONLY); 
    if (fd == -1)
        return (perror("[NO TEXTURE]"), 0);
    close (fd);
    fd = open(ft_strtrim(data->NO + 3, "\n"), O_RDONLY); 
    if (fd == -1)
        return (perror("[SO TEXTURE]"), 0);
    close (fd);
    fd = open(ft_strtrim(data->NO + 3, "\n"), O_RDONLY); 
    if (fd == -1)
        return (perror("[EA TEXTURE]"), 0);
    close (fd);
    fd = open(ft_strtrim(data->NO + 3, "\n"), O_RDONLY); 
    if (fd == -1)
        return (perror("[WE TEXTURE]"), 0);
    close (fd);
    return (1);
}

void printtab(char **tab)
{
    int i = 0;
    while (tab[i])
    {
        printf("tab = %s\n", tab[i]);
        i++;
    }
}

static int check_fc_colors(t_parsing *data)
{
    char **splitted_f;
    char **splitted_c;

    splitted_f = ft_split(data->F + 3, ',');
    if (!is_valid_color_tab(splitted_f))
        return (ft_freetab(splitted_f), 0);
    ft_freetab(splitted_f);
    splitted_c = ft_split(data->C + 3, ',');
    if (!is_valid_color_tab(splitted_c))
        return (ft_freetab(splitted_c), 0);    
    ft_freetab(splitted_c);
    return (1);
}

int check_datas(t_parsing *data)
{
    if (!check_textures_files(data))
    {
        printf("texture files are invalid\n");
        return (0);
    }
    if (!check_fc_colors(data))
        return (0);
    return (1);
}
