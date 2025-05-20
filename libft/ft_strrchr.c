#include "libft.h"

// Finds the first occurrence of a character in a string.
char	*ft_strrchr(const char *str, int c)
{
	long	i;

	i = ft_strlen(str);
	if (c == 0)
		return ((char *)str + i);
	while (i >= 0)
	{
		if (str[i] == (unsigned char)c)
			return ((char *)str + i);
		i--;
	}
	return (NULL);
}
