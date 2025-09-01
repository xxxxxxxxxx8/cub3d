#include "cub3d.h"

void	free_split(char **split)
{
	(void)split;
}

static int	init_arena_and_data(t_parse_data *data, t_arena *arena)
{
	char	arena_buffer[1024 * 1024];

	if (arena_init(arena, arena_buffer, sizeof(arena_buffer), 
				   ARENA_DEFAULT_ALIGNMENT) != ARENA_OK)
		ft_error("Failed to initialize memory arena");
	init_parse_data(data);
	data->arena = arena;
	return (1);
}

static int	parse_and_validate(char *filename, t_parse_data *data)
{
	if (!parse_cub_file(filename, data))
	{
		cleanup_parse_data(data);
		ft_error("Invalid .cub file");
		return (0);
	}
	printf("Parsing successful!\n");
	printf("Map size: %dx%d\n", data->map_width, data->map_height);
	printf("Player position: (%.1f, %.1f) facing %c\n", 
		   data->player.x, data->player.y, data->player.dir);
	return (1);
}

int	main(int argc, char *argv[])
{
	t_parse_data	data;
	t_arena			arena;

	ft_check_args(argc, argv);
	init_arena_and_data(&data, &arena);
	parse_and_validate(argv[1], &data);
	cleanup_parse_data(&data);
	return (0);
}
