/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 08:43:09 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/06 22:43:25 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*my_free(char *stash, char *buffer)
{
	free(stash);
	free(buffer);
	return (NULL);
}

char	*read_the_file(int fd, char *stash)
{
	char		*buffer;
	ssize_t		bytes_read;
	char		*temp;

	if (ft_strchr(stash, '\n'))
		return (stash);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (my_free(stash, NULL));
	buffer[0] = '\0';
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(buffer, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (my_free(stash, buffer));
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		if (temp == NULL)
			return (my_free(stash, buffer));
		free(stash);
		stash = temp;
	}
	free(buffer);
	return (stash);
}

char	*get_line(char *stash)
{
	char	*line;
	size_t	i;

	if (stash == NULL || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	line = ft_substr(stash, 0, i + 1);
	return (line);
}

char	*get_remained(char *stash, char **line)
{
	size_t	i;
	char	*remain;

	if (stash == NULL)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (stash[i] == '\0' || stash[i + 1] == '\0')
	{
		free(stash);
		return (NULL);
	}
	remain = ft_substr(stash, i + 1, ft_strlen(stash) - i - 1);
	free(stash);
	if (remain == NULL)
	{
		free(*line);
		*line = NULL;
		return (NULL);
	}
	return (remain);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE < 1 || fd >= 1024)
		return (NULL);
	stash[fd] = read_the_file(fd, stash[fd]);
	if (stash[fd] == NULL)
		return (NULL);
	line = get_line(stash[fd]);
	if (line == NULL)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = get_remained(stash[fd],  &line);
	return (line);
}
