#include "libft.h"

// Sets a memory area to a specified value.
void	*ft_memset(void *pointer, int value, size_t count)
{
	size_t	i;

	i = count;
	while (count-- > 0)
		*(unsigned char *)pointer++ = (unsigned char)value;
	return (pointer - i);
}
