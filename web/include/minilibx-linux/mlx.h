#ifndef MLX_H
# define MLX_H

void	*mlx_init(void);
void	*mlx_new_window(void *mlx, int width, int height, char *title);
int		mlx_clear_window(void *mlx, void *window);
int		mlx_destroy_window(void *mlx, void *window);
int		mlx_destroy_display(void *mlx);
void	*mlx_new_image(void *mlx, int width, int height);
void	*mlx_xpm_file_to_image(void *mlx, char *path, int *width, int *height);
char	*mlx_get_data_addr(void *image, int *bpp, int *line_length, int *endian);
int		mlx_put_image_to_window(void *mlx, void *window, void *image, int x, int y);
int		mlx_destroy_image(void *mlx, void *image);
int		mlx_hook(void *window, int event, int mask, int (*handler)(), void *data);
int		mlx_key_hook(void *window, int (*handler)(), void *data);
int		mlx_loop_hook(void *mlx, int (*handler)(), void *data);
int		mlx_loop(void *mlx);
int		mlx_loop_end(void *mlx);

#endif
