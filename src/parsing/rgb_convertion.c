#include "cube3D.h"

unsigned int	rgb_to_hex(int r, int g, int b)
{
	return ((r & 0xff) << 16) + ((g & 0xff) << 8) + (b & 0xff);
}

unsigned int	str_to_ulong(char *str, char *hextab)
{
	unsigned int	ret;
    int				i;
	int				value;

    ret = 0;
    i = 0;

	while (str[i] && str[i] != '"' && str[i] != ',')
	{
		value = 0;
		while (hextab[value] && hextab[value] != str[i])
			value++;
		ret = ret * 16 + value;
		i++;
	}
	return (ret);
}
