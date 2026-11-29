/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamutan <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 17:06:12 by mamutan           #+#    #+#             */
/*   Updated: 2026/11/01 17:06:28 by mamutan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_free_and_null(char **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
	return (NULL);
}

static char	*extract_line(char **saved)
{
	char	*line;
	char	*temp;
	size_t	i;

	i = 0;
	while ((*saved)[i] && (*saved)[i] != '\n')
		i++;
	if ((*saved)[i] == '\n')
	{
		line = ft_substr(*saved, 0, i + 1);
		temp = ft_strdup(*saved + i + 1);
		free(*saved);
		*saved = temp;
		if (!**saved)
			ft_free_and_null(saved);
	}
	else
	{
		line = ft_strdup(*saved);
		ft_free_and_null(saved);
	}
	return (line);
}

static char	*read_and_store(int fd, char *saved)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free_and_null(&saved));
	bytes_read = 1;
	while (!ft_strchr(saved, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buffer);
			return (ft_free_and_null(&saved));
		}
		buffer[bytes_read] = '\0';
		temp = saved;
		saved = ft_strjoin(temp, buffer);
		free(temp);
	}
	free(buffer);
	return (saved);
}

char	*get_next_line_bonus(int fd)
{
	static char	*saved[4096];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 4096)
		return (NULL);
	saved[fd] = read_and_store(fd, saved[fd]);
	if (!saved[fd])
		return (NULL);
	line = extract_line(&saved[fd]);
	return (line);
}
