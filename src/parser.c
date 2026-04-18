/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   parser.c                                          ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/07/13 11:54:39 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/04/18 19:17:45 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h" 

int	correct_input(int ac)
{
	if (ac == 1 || ac > 2)
	{
		ft_printf(ERR "Please specify a .ber map to play. "
			"You can choose a map from maps directory\n"
			"or create your own! The rules are simple:\n"
			"a map is a rectangle with 1 for wall and "
			"0 for paths. You also need E for exit "
			"and P for the Vagabond, and any amount of "
			"items for him to collect, represented by C.\n");
		return (0);
	}
	return (1);
}

bool	map_name(char *filename)
{
	int	length;

	length = ft_strlen(filename);
	if (length < 4 || ft_strncmp((filename + length - 4), ".ber", 4))
	{
		ft_printf(ERR FILENAME);
		return (true);
	}
	return (false);
}

char	**read_map(int fd)
{
	char	**map;
	char	*line;
	int		i;
	int		count;
	char	**tmp;

	map = NULL;
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		tmp = malloc(sizeof(char *) * (count + 2));
		if (!tmp)
		{
			i = 0;
			while (map && i < count)
				free(map[i++]);
			free(map);
			free(line);
			return (NULL);
		}
		i = 0;
		while (i < count)
		{
			tmp[i] = map[i];
			i++;
		}
		tmp[count++] = line;
		tmp[count] = NULL;
		free(map);
		map = tmp;
		line = get_next_line(fd);
	}
	return (map);
}

char	**load_map(char *av)
{
	char	**map;
	int		fd;

	fd = open(av, O_RDONLY);
	if (fd < 0)
	{
		ft_printf(ERR NOTEXIST);		
		return (NULL);
	}
	map = read_map(fd);
	close(fd);
	if (!map)
		return (ft_printf(ERR EMPTY), NULL);
	return (map);
}