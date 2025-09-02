/* parser.c */
#include "cub3.h"
#include <fcntl.h>
#include <stdlib.h>
static void trim_newline(char *s)
{
    int i = ft_strlen(s);
    if (i > 0 && s[i - 1] == '\n')
        s[i - 1] = '\0';
}

static char *skip_ws(char *s)
{
    while (*s && (*s == ' ' || *s == '\t'))
        s++;
    return s;
}

void check_argc(int argc, char *argv[])
{
    int len;
    char *file;
    int fd;

    if (argc != 2)
    {
        ft_printf("Error!\n");
        exit(1);
    }
    len = ft_strlen(argv[1]);
    if (len < 5 || ft_strncmp(argv[1] + len - 4, ".cub", 4) != 0)
    {
        ft_printf("Error!\n");
        exit(1);
    }
    file = argv[1];
    fd = open(file, O_RDONLY);
    if (fd == -1)
    {
        ft_printf("Error!\n");
        exit(1);
    }
    close(fd);
}

void init_data(s_parser_data *data)
{
    ft_memset(data, 0, sizeof(s_parser_data));
    
    data->flor = malloc(sizeof(s_color));
    data->ceiling = malloc(sizeof(s_color));
    
    if (!data->flor || !data->ceiling)
    {
        ft_printf("Error: Arena memory allocation failed!\n");
        exit(1);
    }
    
    // Initialize with -1 to distinguish from valid black (0,0,0)
    data->flor->r = -1;
    data->flor->g = -1; 
    data->flor->b = -1;
    data->flor->rgb = 0;
    
    data->ceiling->r = -1;
    data->ceiling->g = -1;
    data->ceiling->b = -1;
    data->ceiling->rgb = 0;
}

static void assign_rgb(s_parser_data *data, char type, int r, int g, int b)
{
    if (type == 'F')
    {
        if (data->flor->r != -1)  // Check if already set
        {
            ft_printf("Error: Duplicate floor color identifier!\n");
            exit(1);
        }
        data->flor->r = r;
        data->flor->g = g;
        data->flor->b = b;
        data->flor->rgb = (r << 16) | (g << 8) | b;
    }
    else if (type == 'C')
    {
        if (data->ceiling->rgb != 0)  
        {
            ft_printf("Error: Duplicate ceiling color identifier!\n");
            exit(1);
        }
        data->ceiling->r = r;
        data->ceiling->g = g;
        data->ceiling->b = b;
        data->ceiling->rgb = (r << 16) | (g << 8) | b;
    }
}

int path_color(char *line, s_parser_data *data)
{
    int r = 0, g = 0, b = 0;
    char type;
    char *p;

    if (!line || !data)
        return (-1);

    p = skip_ws(line);
    type = p[0]; 
    if (type != 'F' && type != 'C')
        return (-1);

    p += 2; 
    p = skip_ws(p); 

    r = ft_atoi(p);
    while (*p && *p != ',')
        p++;
    if (*p == ',')
        p++;
    p = skip_ws(p);
    
    g = ft_atoi(p);
    while (*p && *p != ',')
        p++;
    if (*p == ',')
        p++;
    p = skip_ws(p);
    
    b = ft_atoi(p);

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
    {
        ft_printf("Error: RGB values must be between 0-255!\n");
        exit(1);
    }
    assign_rgb(data, type, r, g, b);
    ft_printf("Parsed RGB %c: %d,%d,%d\n", type, r, g, b);
    return (0);
}
void tcheck_path_xmp(char *path)
{
	int len = ft_strlen(path);
	int fd;
	
	if( len < 4 || ft_strncmp(path + len - 4, ".xpm", 4) != 0 )
	{
		ft_printf("Error: Texture file must have .xpm extension!\n");
		exit(1);
	}
	fd = open(path, O_RDONLY);
	if(fd == -1)
	{
		ft_printf("Error: Cannot open texture file [%s]!\n", path);
		exit(1);
	}
	close(fd);  
}

static void store_tex_path(char **dst, char *path)
{
    char *p = skip_ws(path);
    trim_newline(p);
    tcheck_path_xmp(p);  
    if (*dst == NULL)
        *dst = arena_strdup(data->arena, p);  // Use arena instead of ft_strdup
	else
	{
		ft_printf("Error: Duplicate texture identifier!\n");
		exit(1);
	}
}

int path_texter(char *line, s_parser_data *data)
{
    char *p = skip_ws(line);

    if (ft_strncmp(p, "NO ", 3) == 0)
    {
        store_tex_path(&data->no_tex.path, p + 3);
        ft_printf("NO texture path: [%s]\n", data->no_tex.path);
    }
    else if (ft_strncmp(p, "SO ", 3) == 0)
    {
        store_tex_path(&data->so_tex.path, p + 3);
        ft_printf("SO texture path: [%s]\n", data->so_tex.path);
    }
    else if (ft_strncmp(p, "WE ", 3) == 0)
    {
        store_tex_path(&data->we_tex.path, p + 3);
        ft_printf("WE texture path: [%s]\n", data->we_tex.path);
    }
    else if (ft_strncmp(p, "EA ", 3) == 0)
    {
        store_tex_path(&data->ea_tex.path, p + 3);
        ft_printf("EA texture path: [%s]\n", data->ea_tex.path);
    }
    else
        return (1); 
    return (0);
}

void parse_maps(char *file, s_parser_data *data)
{
    int fd;
    char *line;
    int ret;

    fd = open(file, O_RDONLY);
    if (fd < 0)
        return;

    while ((line = get_next_line(fd)) != NULL)
    {
        
        if(*line == '\n' || *line == '\0')
        {
            free(line);
            continue;
        }
        
        ret = path_texter(line, data);
        
        if (ret != 0)
        {
            if (ft_strncmp(skip_ws(line), "F ", 2) == 0 || ft_strncmp(skip_ws(line), "C ", 2) == 0)
            {
                path_color(line, data);
            }
            else
            {
                ft_printf("Map line: %s", line);
            }
        }
        free(line);
    }
    close(fd);
}

void ft_error(void)
{
    ft_printf("Error!\n");
    exit(1);
}

void cleanup_data(s_parser_data *data)
{
    // With arena, we just need to destroy the arena and free the arena struct
    if (data->arena)
    {
        arena_destroy(data->arena);
        free(data->arena);
        data->arena = NULL;
    }
    // All other memory (colors, texture paths) are automatically freed with arena
}

int validate_config(s_parser_data *data)
{
    if (!data->no_tex.path || !data->so_tex.path || 
        !data->we_tex.path || !data->ea_tex.path)
    {
        ft_printf("Error: Missing texture configuration!\n");
        return (0);
    }
    
    if (data->flor->r == -1 || data->ceiling->r == -1)
    {
        ft_printf("Error: Missing color configuration!\n");
        return (0);
    }
    
    ft_printf("✅ All configuration elements found!\n");
    return (1);
}

int main(int argc, char **argv)
{
    s_parser_data data;

    check_argc(argc, argv);
    init_data(&data);
    parse_maps(argv[1], &data);
    
    if (!validate_config(&data))
    {
        cleanup_data(&data);
        return (1);
    }
    
    ft_printf("\n=== PARSING COMPLETE ===\n");
    if (data.flor && data.ceiling)
    {
        ft_printf("Floor RGB: %d,%d,%d\n", data.flor->r, data.flor->g, data.flor->b);
        ft_printf("Ceiling RGB: %d,%d,%d\n", data.ceiling->r, data.ceiling->g, data.ceiling->b);
    }

    cleanup_data(&data);

    return (0);
}
