#include "libft.h"

// Converts a string to lowercase.
int	ft_tolower(int character)
{
	if (character >= 65 && character <= 90)
		return ((unsigned char)(character + 32));
	return (character);
}
