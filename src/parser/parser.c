// TODO: add 42 header
#include "parser.h"

// TODO: add a function parse that take parser_data object and fill it
// prototype: int parse(t_parser_data *p_data);
int	parse(int ac, char **av, t_parser_data *p_data)
{
	rp_check_args(av, ac);
	rp_init_data(p_data);
	rp_get_config(av[1], p_data);
	check_required_elements(p_data);
	rp_valid_map(p_data);
	return (0);
}
