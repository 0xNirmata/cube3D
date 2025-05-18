#include "cube3D.h"

static void check_cf_color(t_parsing *data, char *line, int *data_infos)
{
    if (ft_strncmp(line, "F ", 2) == 0)
    {
        data->F = line;
        *data_infos += 1;
    }
    if (ft_strncmp(line, "C ", 2) == 0)
    {
        data->C = line;
        *data_infos += 1;
    }
}

static void check_textures_orientation(t_parsing *data, char *line, int *data_infos)
{
    if (ft_strncmp(line, "NO ", 3) == 0)
    {
        data->NO = ft_strdup(line);
        *data_infos += 1;
    }
    if (ft_strncmp(line, "SO ", 3) == 0)
    {
        data->SO = ft_strdup(line);
        *data_infos += 1;
    }
    if (ft_strncmp(line, "WE ", 3) == 0)
    {
        data->WE = ft_strdup(line);
        *data_infos += 1;
    }
    if (ft_strncmp(line, "EA ", 3) == 0)
    {
        data->EA = ft_strdup(line);
        *data_infos += 1;
    }
}

static int check_empty_line(char *str)
{
    int i; 

    if (!str)
        return (0);
    i = 0;
    while (str[i])
    {
        if (str[i] != ' ' && str[i] != '\n')
            return (1);
        i++;
    }
    return (0);
}

static int fill_map(t_parsing *data, t_list *list, int pos)
{
    int i;
    t_list *tmp;

    tmp = list;
    i = -1;
    while (++i != pos && tmp)
        tmp = tmp->next;
    tmp = list;
    i = 0;
    while (tmp)
    {
        i += check_empty_line((char *)tmp->content);
        tmp = tmp->next;
    }
    printf("pos = %d and i = %d\n", pos, i);
    data->map = (char **)malloc(sizeof(char *) * (i - pos + 1));
    i = -1;
    tmp = list;
    while (tmp)
    {
        if (check_empty_line((char *)tmp->content))
            data->map[++i] = ft_strdup((char *)tmp->content);
        tmp = tmp->next;
    }
    data->map[i+1] = NULL;
    return (ft_lstclear(&list, free), 0);
}

int fill_datas(t_parsing *data, int file)
{
    t_list *list;
    char *line;
    int data_infos;
    int i;
    int mapfound;

    mapfound = 0;
    list = NULL;
    i = 0;
    data_infos = 0;
    while (1)
    {
        line = get_next_line(file);
        if (!list)
            list = ft_lstnew(line);
        else
            ft_lstadd_back(&list, ft_lstnew(line));
        if (!line)
            break;
        check_textures_orientation(data, line, &data_infos);
        check_cf_color(data, line, &data_infos);
        if (data_infos != 6 && !mapfound)
            i++;
        else
        {
            if (check_empty_line(line))
                mapfound = 1;
            else 
                i++;   
        }
    }
    if (data_infos != 6)
        return (0);
    return (fill_map(data, list, i), 1);
}
