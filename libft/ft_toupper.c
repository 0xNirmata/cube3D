#include "libft.h"

// Converts a string to uppercase.
int	ft_toupper(int character)
{
	if (character >= 97 && character <= 122)
		return ((unsigned char)(character - 32));
	return (character);
}
