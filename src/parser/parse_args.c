// TODO: add 42 header
#include "parser.h"

void rp_check_args(char *argv[], int argc)
{
	int fd;
	int len;

	if (argc != 2)
		ft_error("Invalid number of arguments");
	len = ft_strlen(argv[1]);
	if (len < 5 || ft_strncmp(argv[1] + len - 4, ".cub", 4) != 0)
		ft_error("File extension must be .cub");
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		ft_error("Cannot open file");
	close(fd);
}

void ft_error(char *msg)
{
	// TODO: write errors in stderr using write syscall
	if (*msg)
		ft_printf("Error :%s\n", msg);
	else
		ft_printf("Error\n");
	// TODO: clean before exit
	// TODO: add a function that frees the parser_data struct
	exit(1);
}

void rp_init_data(t_parser_data *data)
{
	ft_memset(data, 0, sizeof(t_parser_data));
	// TODO:: fix memory leak
    data->flor = malloc(sizeof(t_pcolor));
    data->ceiling = malloc(sizeof(t_pcolor));
    data->player = malloc(sizeof(t_pplayer));
    if (!data->flor || !data->ceiling || !data->player)
        ft_error("Memory allocation failed");

    data->flor->r = -1;
    data->ceiling->r = -1;
    data->map = NULL;
    data->map_height = 0;
} 
char *ws_sk(char *str)
{
	while (*str && (*str == ' ' || *str == '\n'))
		str++;
	return (str);
}
