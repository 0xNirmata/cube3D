#include "libft.h"

// Moves memory safely, handling overlaps.
void	*ft_memmove(void *destination, const void *source, size_t size)
{
	char		*dest;
	const char	*src;

	if (!destination && !source)
		return (NULL);
	dest = destination;
	src = source;
	if (dest > src)
	{
		while (size--)
			dest[size] = src[size];
	}
	else
		ft_memcpy(dest, src, size);
	return (destination);
}
