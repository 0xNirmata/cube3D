#include "cube3D.h"

void printlist(t_list *list)
{
    t_list *tmp = list;

    while (tmp)
    {
        printf("%s", (char *)tmp->content);
        tmp = tmp->next;
    }
}

void    fill_color_struct(t_list *list, t_texture *tex)
{
    t_list *tmp;

    tmp = list;
    while (tmp)
    {
        if (ft_strncmp((char *)tmp->content + 2, " c #", 4) == 0)
        {
            tex->pixel_color->letter = ((char *)tmp->content)[1];
            tex->pixel_color->hex_value = (char *)tmp->content +;
        }
        tmp = tmp->next;
    }
}

int    fill_colors_table(int fd, t_texture *tex)
{
    char *line;
    t_list *list;

    list = NULL;
    if (fd < 0)
        return (0);
    while (1)
    {
        line = get_next_line(fd);
        printf("line -> %s\n", line);
        if (!line)
            break;
        if (ft_strchr(line, '"') == NULL)
        {
            free(line);
            continue;
        }
        if (!list)
            list = ft_lstnew(line);
        else
            ft_lstadd_back(&list, ft_lstnew(line));
    }
    fill_color_struct(list, tex);
    return (1);
}
