#include "cube3D.h"

unsigned long	rgb_to_hex(int r, int g, int b)
{
	return ((r & 0xff) << 16) + ((g & 0xff) << 8) + (b & 0xff);
}

unsigned long	str_to_ulong(char *str, char *hextab)
{
	int size;
    int value;
    int ret;

    ret = 0;
	size = ft_strlen(str) - 1;
	while (size >= 0)
	{
        value = 0;
        while (hextab[value] != str[size])
        {
            value++;
        }
        ret += value * pow(16, size);
        size--;
	}
    return (ret);
}