/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   solong.h                                          ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/07/13 15:22:31 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/04/18 19:17:24 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#ifndef SOLONG_H
# define SOLONG_H
# include "MLX42.h"
# include "libft.h"
# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <fcntl.h>
# define PPI 64 //pixels per img
# define STEP 4 //steps of movement
# define SQUEEZE 50 //wall forgiveness
# define OFFSET 20 //for stepcounter on screen
# define STEPSCOUNT "Strides taken: "
# define ERR "Error\n"
# define NOPATH "Map has no valid path\n"
# define FILENAME "Incorrect filename\n"
# define NOTEXIST "File doesn't exist\n"
# define EMPTY "Empty file\n"
# define FORMAT "Incorrect map formatting\n"
# define PLAYER "BAD DRAFT: too many Vagabonds\n"
# define NOITEMS "Vagabond has nothing to collect :c\n"
# define NOEXIT "There is no escape...\n"
# define MANYEXITS "Vagabond is indecisive...\n"
# define MAPTOOBIG "Map is too big\n"
# define MAPTOOSMALL "Map is too small\n"
# define MAPEDGES "Uneven edges/newlines in the map\n"
# define ENDGAME "\nVAGABOND SLIPPED INTO THE FOREST\nThe end!\n"

typedef struct s_satchel
{
	mlx_t		*window;
	mlx_image_t	*images[8];
	int			vagabox;
	int			vagaboy;
	int			map_width;
	int			map_height;
	int			x;
	int			y;
	int			total_items;
	int			collected_items;
	int			path_found;
	int			start_x;
	int			start_y;
	int			movecount;
	char		*countstr;
	mlx_image_t	*countonscreen;
	int			pixel_width;
	int			pixel_height;
}	t_satchel;

enum e_textures
{
	TREE,
	PATH,
	EXIT,
	BOOT,
	HAMMER,
	SWORD,
	BOW,
	VAGABOND,
};
//MAIN
void			ft_hook(void *window);
//WINDOW
mlx_t			*window_init(void);
void			ft_error(void);
void			window_close(t_satchel *satchel);
void			window_setup(t_satchel *satchel);
void			window_size(char **map, t_satchel *satchel);
void			delete_image(t_satchel *satchel);
//MAP TO WINDOW
void			img_processor(t_satchel *satchel);
mlx_texture_t	*textures(const char *filename);
//MAP LOADING
int				correct_input(int ac);
bool			map_name(char *filename);
char			**load_map(char *av);
//MAP CHECKS
int				map_valid(char **map, t_satchel *satchel);
int				pathfinder(char **map, t_satchel *satchel);
void			depth_search(char **map, int **visited, t_satchel *satchel);
bool			edges(char **map);
int				count_anything(char **map, char c);
size_t			line_length(char *line);
int				check_and_count_chars(char **map);
//MAP DRAWING
void			map_height(char **map, t_satchel *satchel);
void			handle_map(char **map, t_satchel *satchel, int y);
void			put_stuff_on_the_map(int i, int y,
					t_satchel *satchel, char **map);
void			draw_items(t_satchel *satchel);
void			draw_woodland(t_satchel *satchel, int y, char c);
void			notice_vagabond(t_satchel *satchel, int y);
//ACTIONS
void			collect(t_satchel *satchel);
void			movement(t_satchel *satchel);
void			count_moves(t_satchel *satchel);
bool			collected_all(t_satchel *satchel);
//MOVEMENTS
void			move_down(t_satchel *satchel);
void			move_up(t_satchel *satchel);
void			move_right(t_satchel *satchel);
void			move_left(t_satchel *satchel);
//DID IT DO
bool			did_it_hit(mlx_instance_t instance_1,
					mlx_instance_t instance_2, int d);
bool			did_it_hit_wall(t_satchel *satchel);
bool			did_it_hit_exit(t_satchel *satchel);
bool			did_he_move(t_satchel *satchel);

#endif