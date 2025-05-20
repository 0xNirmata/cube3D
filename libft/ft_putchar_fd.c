#include "libft.h"

// Writes a character to a file descriptor.
void	ft_putchar_fd(char c, int fd)
{
	if (fd < 0)
		return ;
	write(fd, &c, 1);
}
