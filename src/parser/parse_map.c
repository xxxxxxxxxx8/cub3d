// TODO: add 42 header
// TODO: fix norminette
#include "parser.h"

void check_xpm(char *line)
{
    int len;
    int fd;
    len = ft_strlen(line);
    if(len > 0 && line[len -1] == '\n')
    {
        line[len - 1] = '\0';
        len--;
    }
    if (len < 4 || ft_strncmp(line + len - 4, ".xpm", 4) != 0)
        ft_error("Texture must be .xpm");
    fd = open(line, O_RDONLY);
    if (fd < 0)
        ft_error("Cannot open texture file");
    close(fd);
}

int is_map(char *line)
{
	char *p;

	p = ws_sk(line);
	if (*p == '\0')
		return (0);
	while (*p && *p != '\n')
	{
		if (*p != '0' && *p != '1' && *p != 'N' && *p != 'S'
			&& *p != 'E' && *p != 'W' && *p != ' ')
			return (0);
		p++;
	}
	return (1);
}

void rp_config(char *line, t_parser_data *data, int *map_started, int *count)
{
	if (texter(line, data) || color(line, data))
		return;
	else if (is_map(line))
	{
		*map_started = 1; 
		cpy_map(line, data, count);
	}
	else
		ft_error("Invalid line in file");
}

void rp_check_config(char *line , t_parser_data *data, int *started_map, int *count)
{
	if(texter(line,data) || color(line, data))
		return;
	else if(is_map(line))
	{
		*started_map = 1 ;
		cpy_map(line,data,count);
	}
	else
		ft_error("Invalid chracter in map");
}

void rp_check_map(char *line ,t_parser_data *data, int *count)
{
	if(is_map(line))
		cpy_map(line,data,count);
	else
		ft_error("Invalid map");
}

void rp_line(char *line , t_parser_data *data , int *started_map , int *count)
{
	if(*line == '\n')
	{	
		if(*started_map && *count > 0)
			ft_error("Invalid newline in map");
		return;
	}
	if(!*started_map)
		rp_check_config(line,data,started_map,count);
	else
		rp_check_map(line,data,count);
}

void rp_get_config(char *file, t_parser_data *data)
{
	int fd;
	char *line;
	int map_started;
	int count;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		ft_error("Cannot open file");
	map_started = 0;
	count = 0;
	while ((line = get_next_line(fd)))
	{
		rp_line(line,data,&map_started,&count);
		free(line); 
	}
	close(fd);
	data->map_height = count;
	if (count == 0)
		ft_error("No map found in file");
}

void cpy_map(char *line, t_parser_data *data, int *count)
{
    int len;
    len = ft_strlen(line);
    if(len > 0 && line[len - 1] == '\n')
        line[len - 1] = '\0';

	// TODO: use malloc instead of realloc
    data->map = realloc(data->map, sizeof(char *) * (*count + 1));
    if(!data->map)
        ft_error("Memory allocation failed");
    data->map[*count] = ft_strdup(line);
    if(!data->map[*count])
        ft_error("Memory allocation failed");
    (*count)++;
}

