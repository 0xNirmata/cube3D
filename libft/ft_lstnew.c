#include "libft.h"

// Creates a new element for a linked list.
t_list	*ft_lstnew(void *content)
{
	t_list	*container;

	container = (t_list *)malloc(sizeof(t_list));
	if (!container)
		return (0);
	container->content = content;
	container->next = NULL;
	return (container);
}
