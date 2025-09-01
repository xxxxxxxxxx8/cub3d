
# 🎯 CUB3D MANDATORY PARSING PLAN (1337)

## 🚀 PHASE 1: SMART PARSING ARCHITECTURE (Days 1-2)

### Day 1: The Foundation Layer 🏗️
**Morning (4h): Parsing Engine Core**
```c
// Smart approach: Build modular parsing system
typedef struct s_parse_data {
    char    **texture_paths[4];  // NO, SO, WE, EA
    int     floor_color[3];      // RGB
    int     ceiling_color[3];    // RGB
    char    **raw_map;           // 2D map array
    int     map_width;
    int     map_height;
    t_player player;             // Position & direction
} t_parse_data;
```

**Afternoon (4h): File Reading & Validation**
- ✅ Read .cub file line by line with `get_next_line`
- ✅ Separate texture/color info from map data
- ✅ Validate file extension (.cub only)
- ✅ Handle empty lines and whitespace elegantly

### Day 2: The Smart Parser 🧠
**Morning (4h): Texture & Color Parsing**
```c
// Creative parsing functions:
int parse_texture_line(char *line, t_parse_data *data);
int parse_color_line(char *line, t_parse_data *data);
int validate_rgb_values(int r, int g, int b);
```

**Afternoon (4h): Map Validation Logic**
- ✅ Find player position (N, S, E, W)
- ✅ Ensure map is closed (surrounded by walls)
- ✅ Flood fill algorithm for open map detection
- ✅ Validate only valid characters: 0, 1, N, S, E, W

## 🎮 PHASE 2: GAME ENGINE BASICS (Days 3-4)

### Day 3: MLX Integration & Window Management 🖼️
**Morning (4h): MLX Setup**
```c
// Clean MLX wrapper structure
typedef struct s_mlx_data {
    void    *mlx_ptr;
    void    *win_ptr;
    void    *img_ptr;
    char    *img_addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
    int     win_width;
    int     win_height;
} t_mlx_data;
```

**Afternoon (4h): Basic 2D Map Display**
- ✅ Draw map as top-down view (debugging tool)
- ✅ Different colors for walls, floor, player
- ✅ Scale map to fit window nicely

### Day 4: Movement & Input System 🕹️
**Morning (4h): Player Movement**
```c
// Smart movement with collision detection
void move_player(t_game *game, int direction);
int check_wall_collision(t_game *game, double new_x, double new_y);
void rotate_player(t_game *game, double angle);
```

**Afternoon (4h): Event Handling**
- ✅ WASD for movement (W=forward, S=backward)
- ✅ A/D for rotation (left/right)
- ✅ ESC to exit cleanly
- ✅ X button (window close) handling

## 🔥 PHASE 3: RAYCASTING MAGIC (Days 5-7)

### Day 5: The Raycasting Algorithm 📐
**Morning (4h): DDA Implementation**
```c
// The heart of the engine - Digital Differential Analyzer
typedef struct s_ray {
    double  ray_dir_x;
    double  ray_dir_y;
    double  delta_dist_x;
    double  delta_dist_y;
    double  side_dist_x;
    double  side_dist_y;
    int     step_x;
    int     step_y;
    int     hit;
    int     side;           // 0=NS wall, 1=EW wall
    double  perp_wall_dist;
} t_ray;
```

**Afternoon (4h): Wall Detection & Distance**
- ✅ Cast rays for each screen column
- ✅ Calculate perpendicular distance (fix fisheye)
- ✅ Determine which wall was hit

### Day 6: 3D Rendering Engine 🎨
**Morning (4h): Wall Height Calculation**
```c
// Transform distance to wall height on screen
int line_height = (int)(SCREEN_HEIGHT / perp_wall_dist);
int draw_start = -line_height / 2 + SCREEN_HEIGHT / 2;
int draw_end = line_height / 2 + SCREEN_HEIGHT / 2;
```

**Afternoon (4h): Complete Scene Rendering**
- ✅ Draw ceiling (top half)
- ✅ Draw walls (middle section)
- ✅ Draw floor (bottom half)
- ✅ Different colors for different wall directions

### Day 7: Polish & Optimization 🛠️
**Morning (4h): Texture Mapping (if time)**
- ✅ Load XPM textures for walls
- ✅ Calculate texture coordinates
- ✅ Map textures based on wall direction

**Afternoon (4h): Error Handling & Edge Cases**
- ✅ Handle invalid maps gracefully
- ✅ Memory leak prevention
- ✅ MLX error handling

## 📋 MANDATORY REQUIREMENTS CHECKLIST

### ✅ Map Parsing Requirements
- [ ] Parse .cub file format correctly
- [ ] Validate all texture paths exist
- [ ] Parse floor/ceiling colors (RGB 0-255)
- [ ] Ensure map is surrounded by walls
- [ ] Find exactly one player start position
- [ ] Handle invalid characters in map

### ✅ Game Engine Requirements
- [ ] MLX window opens and displays
- [ ] WASD movement works smoothly
- [ ] A/D keys rotate view
- [ ] ESC closes program cleanly
- [ ] Window X button exits properly
- [ ] No walking through walls

### ✅ Raycasting Requirements
- [ ] 3D perspective view rendered
- [ ] Different colors for wall directions
- [ ] Smooth movement and rotation
- [ ] No fisheye effect
- [ ] Floor and ceiling colors displayed

## 🎯 DAILY SUCCESS TARGETS

**Day 1**: Parse any .cub file successfully
**Day 2**: Map validation catches all errors
**Day 3**: Window opens, shows 2D map view
**Day 4**: Player moves around map
**Day 5**: First ray hits wall correctly
**Day 6**: Full 3D view working
**Day 7**: Ready for evaluation!

## 🧠 CREATIVE PROBLEM-SOLVING TIPS

### When Stuck on Parsing:
1. **Test with minimal maps** - single room first
2. **Print everything** - see exactly what you're parsing
3. **Use your existing libft functions** - don't reinvent the wheel

### When Stuck on Raycasting:
1. **Draw it on paper** - trace rays step by step
2. **Use simple test maps** - no complex shapes initially
3. **Print ray data** - direction, distance, hit position
4. **Compare with online raycasting tutorials**

### Memory Management:
```c
// Always clean up properly
void cleanup_game(t_game *game)
{
    if (game->mlx_data.img_ptr)
        mlx_destroy_image(game->mlx_data.mlx_ptr, game->mlx_data.img_ptr);
    if (game->mlx_data.win_ptr)
        mlx_destroy_window(game->mlx_data.mlx_ptr, game->mlx_data.win_ptr);
    // Free map, textures, etc.
}
```

## 🚀 BONUS IDEAS (After Mandatory)
- Wall collisions with smooth sliding
- Minimap overlay
- Mouse look controls
- Animated sprites
- Sound effects

**FOCUS**: Get mandatory working first, then add creative touches! 🎯
