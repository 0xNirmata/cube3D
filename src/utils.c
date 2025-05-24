#include "cube3D.h"

void	*smalloc(t_mlx *vars, size_t bits)
{
	void	*ret;

	ret = (void *)malloc(bits);
	if (!ret)
		exit_code(6, vars);
	return (ret);
}
