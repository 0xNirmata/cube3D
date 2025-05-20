#include "libft.h"

// Compares two strings up to a given length.
int	ft_strncmp(const char *s1, const char *s2, size_t length)
{
	unsigned char	*temp1;
	unsigned char	*temp2;

	temp1 = (unsigned char *)s1;
	temp2 = (unsigned char *)s2;
	while (length > 0)
	{
		if (*temp1 != *temp2)
			return ((unsigned char)*temp1 - (unsigned char)*temp2);
		if ((unsigned char)*temp1 == '\0')
			return (0);
		temp1++;
		temp2++;
		length--;
	}
	return (0);
}
