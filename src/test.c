#include "cub3.h"

void ft_error(char *msg)
{
	if(*msg)
		ft_printf("Error :%s\n",msg);
	else
		ft_printf("Error\n");
	exit(1);
}

void rp_check_args(char *argv[], int argc)
{
	int fd;
	int len;

	if(argc != 2)
		ft_error("Invalid number of arguments");
	len = ft_strlen(argv[1]);
	if(len < 5 || ft_strncmp(argv[1] + len - 4 , ".cub",4) != 0)
		ft_error("File extension must be .cub");
	
	fd = open(argv[1],O_RDONLY);
	if(fd < 0)
		ft_error("Cannot open file");
	return;
}

void rp_init_data(s_parser_data *data)
{
	ft_memset(data, 0, sizeof(s_parser_data));
    data->flor = malloc(sizeof(s_color));
    data->ceiling = malloc(sizeof(s_color));
    data->player = malloc(sizeof(t_player));
    if (!data->flor || !data->ceiling || !data->player)
        ft_error("Memory allocation failed");

    data->flor->r = -1;
    data->ceiling->r = -1;
    data->map = NULL;
    data->map_height = 0;
} 
char *ws_sk(char *str)
{
	while(*str && (*str == ' ' || *str == '\n'))str++;
	return(str);
}
void check_xpm(char *line)
{
	int len ;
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
int is_so(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"SO ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->so_tex.path) ft_error("Duplicate NO");
		data->so_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int is_no(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"NO ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->no_tex.path) ft_error("Duplicate NO");
		data->no_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int is_we(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"WE ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->we_tex.path) ft_error("Duplicate NO");
		data->we_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int is_ea(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"EA ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->ea_tex.path) ft_error("Duplicate NO");
		data->ea_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int texter(char *line , s_parser_data *data)
{
	char *p = ws_sk(line);
	if(is_no(p,data))
		return(1);
	if(is_so(p,data))
		return(1);
	if(is_we(p,data))
		return(1);
	if(is_ea(p,data))
		return(1);
	return(0);
}

void get_rgb(char **p, int *r , int *g , int *b)
{
   *r = ft_atoi(*p);
    while (**p && **p != ',') (*p)++;
    if (**p == ',') (*p)++;
    *g = ft_atoi(*p);
    while (**p && **p != ',') (*p)++;
    if (**p == ',') (*p)++;
    *b = ft_atoi(*p);
}

void set_color(s_parser_data *data , char type, int r , int g , int b)
{
	if (type == 'F')
    {
        if (data->flor->r != -1) ft_error("Duplicate floor color");
        data->flor->r = r; data->flor->g = g; data->flor->b = b;
        data->flor->rgb = (r << 16) | (g << 8) | b;
    }
	else if(type == 'C')
    {
        if (data->ceiling->r != -1) ft_error("Duplicate ceiling color");
        data->ceiling->r = r; data->ceiling->g = g; data->ceiling->b = b;
        data->ceiling->rgb = (r << 16) | (g << 8) | b;
    }
}

int color(char *line , s_parser_data *data)
{
	char *str;
	str = ws_sk(line);
	int r;
	int g;
	int b;
	if(*str != 'F'  || *str != 'C')
		return(0);
	char type = *str;
	str += 1;
	str = ws_sk(str);
	get_rgb(&str,&r,&g,&b);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        ft_error("RGB must be 0-255");
	set_color(data,type , r , g , b);
	return(1);
}
int is_map(char *line)
{
	char *p;
	p = ws_sk(line);
    if (*p == '\0') return 0;
    while (*p && *p != '\n')
    {
        if (*p != '0' && *p != '1' && *p != 'N' && *p != 'S'
            && *p != 'E' && *p != 'W' && *p != ' ')
            return 0;
        p++;
    }
    return 1;
}
void rp_parse_map(char *file,s_parser_data *data , int *fd_pas)
{
	int fd = open(file,O_RDONLY);
	char *line;
	if(fd < 0)
		ft_error("Connot open file");
	while((line = get_next_line(fd)))
	{
		if(*line == '\n' ){free(line); continue;}
		if(texter(line, data) || color(line,data)){free(line); continue;}
		else if(is_map(line)){free(line); *fd_pas = fd;return;}
		else ft_error("");
		free(line);
	}
	
	close(fd);
}
void get_map_01(int fd, s_parser_data *data)
{
	
}
int main( int argc, char *argv[])
{
	s_parser_data data;
	int fd;

	rp_check_args(argv,argc);
	rp_init_data(&data);
	rp_parse_map(argv[1],&data,&fd);
	get_map_01(fd,&data);
}
