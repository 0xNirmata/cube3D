#include "libft.h"

// Allocates memory and initializes it to zero.
void	*ft_calloc(size_t size, size_t type)
{
	void	*pointer;

	if (type && size > 2147483647 / type)
		return (NULL);
	pointer = (void *)malloc(size * type);
	if (!pointer)
		return (NULL);
	ft_bzero(pointer, size * type);
	return (pointer);
}
