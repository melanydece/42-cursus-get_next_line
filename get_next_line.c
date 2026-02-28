/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mechicai <mechicai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 21:36:16 by mechicai          #+#    #+#             */
/*   Updated: 2026/02/20 11:44:34 by mechicai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*join_and_free(char *stash, char *temp)
{
	char	*new_stash;

	if (!stash)
		stash = ft_strdup("");
	if (!stash)
		return (NULL);
	new_stash = ft_strjoin(stash, temp);
	free(stash);
	return (new_stash);
}

static char	*read_to_stash(char *stash, int fd)
{
	char	*temp;
	ssize_t	bytes;

	temp = malloc(BUFFER_SIZE + 1);
	if (!temp)
		return (free(stash), NULL);
	bytes = 1;
	while (bytes > 0 && !ft_strchr(stash, '\n'))
	{
		bytes = read(fd, temp, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(temp);
			free(stash);
			return (NULL);
		}
		temp[bytes] = '\0';
		stash = join_and_free(stash, temp);
		if (!stash)
			break ;
	}
	free(temp);
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;

	if (!stash || !*stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	line = malloc(i + (stash[i] == '\n') + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*clean_stash(char *stash)
{
	size_t	i;
	char	*new_stash;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_strdup(&stash[i + 1]);
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(stash, fd);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = clean_stash(stash);
	return (line);
}
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;
	int		line_count;

	// 1. Abrimos el archivo
	fd = open("uwu.txt", O_RDONLY);
	line_count = 1;
	while (1)
	{
		line = get_next_line(fd);
		
		// Si es NULL, hemos llegado al final o hay error
		if (line == NULL)
			break ;

		// Imprimimos la línea tal cual viene (ya trae su \n si existía)
		// Usamos un formato para ver el número de línea
		printf("Línea %d: %s", line_count++, line);
		
		// 3. Liberamos CADA línea después de usarla
		free(line);
	}
	// 4. Cerramos el descriptor de archivo
	close(fd);
	printf("\n[Fin del archivo alcanzado]\n");
	return (0);
}