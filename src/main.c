#include "headers/cub3.h"

int main( int argc, char *argv[])
{
	s_parser_data data;

	rp_check_args(argv,argc);
	rp_init_data(&data);
	rp_get_config(argv[1],&data);
	check_required_elements(&data);
	rp_valid_map(&data);
	ft_printf("Map parsed successfully!\n");
	return 0;
}
