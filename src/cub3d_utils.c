#include "cub3d.h"

void	ft_error(char *str)
{
	printf("Error\n%s\n", str);
	exit(1);
}

void	ft_check_args(int argc, char *argv[])
{
	int	len;

	if (argc != 2)
		ft_error("Wrong number of arguments. Usage: ./cub3d <map.cub>");
	len = ft_strlen(argv[1]);
	if (len < 5 || ft_strcmp(argv[1] + len - 4, ".cub") != 0)
		ft_error("Wrong file format. File must have .cub extension");
}

void	init_parse_data(t_parse_data *data)
{
	ft_memset(data, 0, sizeof(t_parse_data));
	data->floor.r = -1;
	data->floor.g = -1;
	data->floor.b = -1;
	data->ceiling.r = -1;
	data->ceiling.g = -1;
	data->ceiling.b = -1;
	data->player.found = 0;
}

void	cleanup_parse_data(t_parse_data *data)
{
	if (data->arena)
		arena_reset(data->arena);
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || 
			c == '\v' || c == '\f' || c == '\r');
}
