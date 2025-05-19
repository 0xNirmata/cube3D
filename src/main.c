#include "cube3D.h"

int	main(int argc, char **argv)
{
	// cube3D();
	t_parsing data;

	verify_parsing(argc, argv, &data);
	free_parsing(&data);
	return (0);
}
