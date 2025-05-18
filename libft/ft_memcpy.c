#include "libft.h"

// Copies memory from one area to another.
void	*ft_memcpy(void *destination, const void *source, size_t size)
{
	unsigned char		*dest;
	const unsigned char	*src;
	size_t				i;

	if (!destination && !source)
		return (NULL);
	dest = destination;
	src = source;
	i = -1;
	while (++i < size)
		dest[i] = src[i];
	return (destination);
}
