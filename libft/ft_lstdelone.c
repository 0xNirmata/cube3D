#include "libft.h"

// Deletes a single element from a linked list.
void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	del(lst->content);
	free(lst);
}
