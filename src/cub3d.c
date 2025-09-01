#include "cub3d.h"

void ft_error(char *str)
{
	printf("Error\n%s\n", str);
	exit(1);
}

void ft_check_args(int argc, char *argv[])
{
	int len;

	if (argc != 2)
		ft_error("Wrong number of arguments. Usage: ./cub3d <map.cub>");
	len = ft_strlen(argv[1]);
	if (len < 5 || ft_strcmp(argv[1] + len - 4, ".cub") != 0)
		ft_error("Wrong file format. File must have .cub extension");
}

void init_parse_data(t_parse_data *data)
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

void cleanup_parse_data(t_parse_data *data)
{
	if (data->arena)
		arena_reset(data->arena);
}

char **ft_split_whitespace(char *str)
{
	char **result;
	int count = 0;
	int i = 0;
	int start;
	int word_count = 0;

	
	while (str[i])
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		if (str[i])
		{
			word_count++;
			while (str[i] && !ft_isspace(str[i]))
				i++;
		}
	}
	
	result = malloc(sizeof(char*) * (word_count + 1));
	if (!result)
		return (NULL);
	
	i = 0;
	while (str[i] && count < word_count)
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		if (str[i])
		{
			start = i;
			while (str[i] && !ft_isspace(str[i]))
				i++;
			result[count] = ft_substr(str, start, i - start);
			count++;
		}
	}
	result[count] = NULL;
	return (result);
}

int ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r');
}

void free_split(char **split)
{
	// Arena allocation - no manual freeing needed
	(void)split;
}

int main(int argc, char *argv[])
{
	int fd;
	t_parse_data data;
	t_arena arena;
	char arena_buffer[1024 * 1024]; // 1MB arena
	
	ft_check_args(argc, argv);
	
	// Initialize arena
	if (arena_init(&arena, arena_buffer, sizeof(arena_buffer), 
				   ARENA_DEFAULT_ALIGNMENT) != ARENA_OK)
		ft_error("Failed to initialize memory arena");
	
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		ft_error("Could not open file");
	
	init_parse_data(&data);
	data.arena = &arena; // Set arena pointer
	
	if (!parse_cub_file(argv[1], &data))
	{
		cleanup_parse_data(&data);
		close(fd);
		ft_error("Invalid .cub file");
	}
	
	printf("Parsing successful!\n");
	printf("Map size: %dx%d\n", data.map_width, data.map_height);
	printf("Player position: (%.1f, %.1f) facing %c\n", 
		   data.player.x, data.player.y, data.player.dir);
	
	cleanup_parse_data(&data);
	close(fd);
	return (0);
}