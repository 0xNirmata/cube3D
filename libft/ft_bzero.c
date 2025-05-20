#include "libft.h"

// Fills a memory area with zeros.
void	ft_bzero(void *pointer, size_t count)
{
	unsigned char	*temp;
	size_t			i;

	temp = pointer;
	i = 0;
	while (i++ < count)
		*temp++ = '\0';
}
