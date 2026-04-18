/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 10:10:10 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/24 12:10:50 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

int	buffercheck(char **buffer)
{
	if (!*buffer)
	{
		*buffer = ft_calloc_gnl(1, 1);
		if (!*buffer)
			return (1);
		return (0);
	}
	return (0);
}

char	*readfile(int fd, char *buffer)
{
	char	*result;
	char	*temp;
	int		chars_read;

	if (buffercheck(&buffer))
		return (NULL);
	result = ft_calloc_gnl((BUFFER_SIZE + 1), sizeof(char));
	if (!result)
		return (free(buffer), NULL);
	chars_read = 1;
	while (chars_read > 0 && !ft_strchr(result, '\n'))
	{
		chars_read = read(fd, result, BUFFER_SIZE);
		if (chars_read == -1)
			return (free(result), free(buffer), NULL);
		result[chars_read] = 0;
		temp = ft_strjoin_gnl(buffer, result);
		if (!temp)
			return (free(result), free(buffer), NULL);
		free(buffer);
		buffer = temp;
	}
	ft_free(&result);
	return (buffer);
}

char	*copyline(char *buffer)
{
	char	*line;
	int		i;

	i = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] != 0 && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		line = ft_calloc_gnl((i + 2), sizeof(char));
	else
		line = ft_calloc_gnl((i + 1), sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i] != 0 && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*lineresidue(char *buffer)
{
	int		i;
	int		j;
	char	*line;

	i = 0;
	j = 0;
	while (buffer[i] != '\0' && buffer[i] != '\n')
		i++;
	if (!buffer[i])
		return (ft_free(&buffer), NULL);
	line = ft_calloc_gnl((ft_strlen(buffer) - i + 1), sizeof(char));
	if (!line)
		return (ft_free(&buffer), NULL);
	i++;
	while (buffer[i] != '\0')
		line[j++] = buffer[i++];
	line[j] = '\0';
	free(buffer);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (ft_free(&buffer), NULL);
	buffer = readfile(fd, buffer);
	if (!buffer)
		return (NULL);
	if (buffer[0] == '\0')
		return (ft_free(&buffer), NULL);
	line = copyline(buffer);
	if (!line)
		return (ft_free(&buffer), NULL);
	buffer = lineresidue(buffer);
	return (line);
}
