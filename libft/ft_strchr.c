#include "libft.h"

// Finds the first occurrence of a character in a string.
char	*ft_strchr(const char *str, int c)
{
	while (*str != '\0' && *str != (unsigned char)c)
	{
		str++;
	}
	if (*str == (unsigned char)c)
	{
		return ((char *)str);
	}
	return (0);
}
