#include "cub3.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "../minilibx-linux/mlx.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600


void check_map_walls(s_parser_data *data);
void check_map_enclosure(s_parser_data *data, int row);
void parse_rgb_values(char **p, int *r, int *g, int *b);
void set_color_data(s_parser_data *data, char type, int r, int g, int b);
void store_map_line(char *line, s_parser_data *data, int *map_count);
int check_no_texture(char *p, s_parser_data *data);
int check_so_texture(char *p, s_parser_data *data);
int check_we_texture(char *p, s_parser_data *data);
int check_ea_texture(char *p, s_parser_data *data);

typedef struct s_game {
    void *mlx;
    void *win;
    void *img;
    char *addr;
    int bits_per_pixel;
    int line_length;
    int endian;
    s_parser_data *data;
} t_game;

void ft_error(char *msg)
{
    if (msg)
        ft_printf("Error: %s\n", msg);
    else
        ft_printf("Error\n");
    exit(1);
}

void check_args(int argc, char *argv[])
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

void init_data(s_parser_data *data)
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

char *skip_ws(char *line)
{
    while (*line && (*line == ' ' || *line == '\t'))
        line++;
    return (line);
}
void check_path_xpm(char *path)
{
    int len = ft_strlen(path);
    int fd;

    if (len > 0 && path[len - 1] == '\n')
    {
        path[len - 1] = '\0';
        len--;
    }

    if (len < 4 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
        ft_error("Texture must be .xpm");
    fd = open(path, O_RDONLY);
    if (fd < 0)
        ft_error("Cannot open texture file");
    close(fd);
}

int check_no_texture(char *p, s_parser_data *data)
{
    if (ft_strncmp(p, "NO ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->no_tex.path) ft_error("Duplicate NO");
        data->no_tex.path = ft_strdup(p);
        return (1);
    }
    return (0);
}

int check_so_texture(char *p, s_parser_data *data)
{
    if (ft_strncmp(p, "SO ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->so_tex.path) ft_error("Duplicate SO");
        data->so_tex.path = ft_strdup(p);
        return (1);
    }
    return (0);
}

int check_we_texture(char *p, s_parser_data *data)
{
    if (ft_strncmp(p, "WE ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->we_tex.path) ft_error("Duplicate WE");
        data->we_tex.path = ft_strdup(p);
        return (1);
    }
    return (0);
}

int check_ea_texture(char *p, s_parser_data *data)
{
    if (ft_strncmp(p, "EA ", 3) == 0)
    {
        p += 3;
        p = skip_ws(p);
        check_path_xpm(p);
        if (data->ea_tex.path) ft_error("Duplicate EA");
        data->ea_tex.path = ft_strdup(p);
        return (1);
    }
    return (0);
}

int path_texter(char *line, s_parser_data *data)
{
    char *p = skip_ws(line);

    if (check_no_texture(p, data))
        return (1);
    if (check_so_texture(p, data))
        return (1);
    if (check_we_texture(p, data))
        return (1);
    if (check_ea_texture(p, data))
        return (1);
    return (0);
}

void parse_rgb_values(char **p, int *r, int *g, int *b)
{
    *r = ft_atoi(*p);
    while (**p && **p != ',') (*p)++;
    if (**p == ',') (*p)++;
    *g = ft_atoi(*p);
    while (**p && **p != ',') (*p)++;
    if (**p == ',') (*p)++;
    *b = ft_atoi(*p);
}

void set_color_data(s_parser_data *data, char type, int r, int g, int b)
{
    if (type == 'F')
    {
        if (data->flor->r != -1) ft_error("Duplicate floor color");
        data->flor->r = r; data->flor->g = g; data->flor->b = b;
        data->flor->rgb = (r << 16) | (g << 8) | b;
    }
    else if (type == 'C')
    {
        if (data->ceiling->r != -1) ft_error("Duplicate ceiling color");
        data->ceiling->r = r; data->ceiling->g = g; data->ceiling->b = b;
        data->ceiling->rgb = (r << 16) | (g << 8) | b;
    }
}

int path_color(char *line, s_parser_data *data)
{
    char *p = skip_ws(line);
    int r, g, b;

    if (*p != 'F' && *p != 'C')
        return (0);
    char type = *p;
    p += 1;
    p = skip_ws(p);
    parse_rgb_values(&p, &r, &g, &b);
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        ft_error("RGB must be 0-255");
    set_color_data(data, type, r, g, b);
    return (1);
}

int is_map_line(char *line)
{
    char *p = skip_ws(line);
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


void parse_map(char *filename, s_parser_data *data, int *fd_ref)
{
    int fd = open(filename, O_RDONLY);
    char *line;
    int in_map = 0;

    if (fd < 0)
        ft_error("Cannot open file");

    while ((line = get_next_line(fd)))
    {
        if (*line == '\n') { free(line); continue; }

        if (!in_map)
        {
            if (path_texter(line, data) || path_color(line, data))
            {
                free(line);
                continue;  
            }
            else if (is_map_line(line))
            {
                free(line);
                *fd_ref = fd;
                return; 
            }
            else
                ft_error("Unknown identifier");
        }
        free(line);
    }
    close(fd);
}

void validate_map(s_parser_data *data)
{
    int player_count = 0;
    int i, j;
    
    if (!data->map || data->map_height == 0)
        ft_error("No map found");
    
    for (i = 0; i < data->map_height; i++)
    {
        for (j = 0; data->map[i][j]; j++)
        {
            if (data->map[i][j] == 'N' || data->map[i][j] == 'S' ||
                data->map[i][j] == 'E' || data->map[i][j] == 'W')
            {
                player_count++;
                data->player->x = j;
                data->player->y = i;
            }
        }
    }
    
    if (player_count != 1)
        ft_error("Map must have exactly one player");
    
    check_map_walls(data);
}

void check_map_walls(s_parser_data *data)
{
    int i, j;
    
    j = 0;
    while (data->map[0][j])
    {
        if (data->map[0][j] != '1' && data->map[0][j] != ' ')
            ft_error("Map must be surrounded by walls");
        j++;
    }
    
    j = 0;
    while (data->map[data->map_height - 1][j])
    {
        if (data->map[data->map_height - 1][j] != '1' && data->map[data->map_height - 1][j] != ' ')
            ft_error("Map must be surrounded by walls");
        j++;
    }
    
    i = 0;
    while (i < data->map_height)
    {
        int len = ft_strlen(data->map[i]);
        if (len == 0)
            ft_error("Empty line in map");
        
        if (data->map[i][0] != '1' && data->map[i][0] != ' ')
            ft_error("Map must be surrounded by walls");
        
        if (data->map[i][len - 1] != '1' && data->map[i][len - 1] != ' ')
            ft_error("Map must be surrounded by walls");
        
        check_map_enclosure(data, i);
        i++;
    }
}

void check_map_enclosure(s_parser_data *data, int row)
{
    int j = 0;
    
    while (data->map[row][j])
    {
        if (data->map[row][j] == '0' || data->map[row][j] == 'N' || 
            data->map[row][j] == 'S' || data->map[row][j] == 'E' || 
            data->map[row][j] == 'W')
        {
            if (row == 0 || !data->map[row - 1][j] || 
                (data->map[row - 1][j] != '1' && data->map[row - 1][j] != '0' &&
                 data->map[row - 1][j] != 'N' && data->map[row - 1][j] != 'S' &&
                 data->map[row - 1][j] != 'E' && data->map[row - 1][j] != 'W'))
                ft_error("Map not properly enclosed");
            
            if (row == data->map_height - 1 || !data->map[row + 1][j] ||
                (data->map[row + 1][j] != '1' && data->map[row + 1][j] != '0' &&
                 data->map[row + 1][j] != 'N' && data->map[row + 1][j] != 'S' &&
                 data->map[row + 1][j] != 'E' && data->map[row + 1][j] != 'W'))
                ft_error("Map not properly enclosed");
        }
        j++;
    }
}

void store_map_line(char *line, s_parser_data *data, int *map_count)
{
    int len = ft_strlen(line);
    if (len > 0 && line[len - 1] == '\n')
        line[len - 1] = '\0';
    
    data->map = realloc(data->map, sizeof(char*) * (*map_count + 1));
    if (!data->map)
        ft_error("Memory allocation failed");
    data->map[*map_count] = ft_strdup(line);
    (*map_count)++;
}

void read_map_lines(int fd, s_parser_data *data)
{
    char *line;
    int map_count = 0;

    while ((line = get_next_line(fd)))
    {
        if (is_map_line(line))
        {
            ft_printf("%s", line);
            store_map_line(line, data, &map_count);
        }
        else if (*line == '\n')
        {
            if (map_count > 0)
            {
                store_map_line("", data, &map_count);
            }
        }
        else
            ft_error("Invalid character in map");
        free(line);
    }
    close(fd);
    data->map_height = map_count;
    validate_map(data);
}

int close_window(t_game *game)
{
    if (game->img)
        mlx_destroy_image(game->mlx, game->img);
    if (game->win)
        mlx_destroy_window(game->mlx, game->win);
    if (game->mlx)
        mlx_destroy_display(game->mlx);
    exit(0);
    return (0);
}

int key_hook(int keycode, t_game *game)
{
    if (keycode == 65307) // ESC key
        close_window(game);
    return (0);
}

void my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
    char *dst;

    dst = game->addr + (y * game->line_length + x * (game->bits_per_pixel / 8));
    *(unsigned int*)dst = color;
}

void render_background(t_game *game)
{
    int x, y;
    
    // Render ceiling (top half)
    for (y = 0; y < WINDOW_HEIGHT / 2; y++)
    {
        for (x = 0; x < WINDOW_WIDTH; x++)
        {
            my_mlx_pixel_put(game, x, y, game->data->ceiling->rgb);
        }
    }
    
    // Render floor (bottom half)  
    for (y = WINDOW_HEIGHT / 2; y < WINDOW_HEIGHT; y++)
    {
        for (x = 0; x < WINDOW_WIDTH; x++)
        {
            my_mlx_pixel_put(game, x, y, game->data->flor->rgb);
        }
    }
}

void render_frame(t_game *game)
{
    // Clear image
    ft_memset(game->addr, 0, WINDOW_WIDTH * WINDOW_HEIGHT * (game->bits_per_pixel / 8));
    
    // Render background
    render_background(game);
    
    // Put image to window
    mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
}

void init_window(t_game *game, s_parser_data *data)
{
    game->data = data;
    game->mlx = mlx_init();
    if (!game->mlx)
        ft_error("Failed to initialize MLX");
    
    game->win = mlx_new_window(game->mlx, WINDOW_WIDTH, WINDOW_HEIGHT, "cub3D");
    if (!game->win)
        ft_error("Failed to create window");
    
    game->img = mlx_new_image(game->mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!game->img)
        ft_error("Failed to create image");
    
    game->addr = mlx_get_data_addr(game->img, &game->bits_per_pixel, 
                                   &game->line_length, &game->endian);
    
    // Set up hooks
    mlx_hook(game->win, 17, 1L<<17, close_window, game); // Close button
    mlx_key_hook(game->win, key_hook, game); // Key events
    
    // Render first frame
    render_frame(game);
}

int main(int argc, char *argv[])
{
    s_parser_data data;
    t_game game;
    int fd;

    check_args(argc, argv);
    init_data(&data);
    parse_map(argv[1], &data, &fd);
    read_map_lines(fd, &data);
    ft_printf("Map validation passed!\n");
    
    // Initialize window and start rendering
    init_window(&game, &data);
    ft_printf("Window initialized!\n");
    
    // Start MLX loop
    mlx_loop(game.mlx);

    return (0);
}

