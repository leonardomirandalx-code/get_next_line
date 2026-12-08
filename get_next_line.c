/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leomiran <leomiran@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 04:04:38 by leomiran          #+#    #+#             */
/*   Updated: 2026/12/08 04:04:40 by leomiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	t_items				items;
	static t_keep_items	keepers;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	items = (t_items){0};
	items.buffer = malloc(1);
	if (!items.buffer)
		return (NULL);
	items.buffer[0] = '\0';
	if (keepers.keep_start)
	{
		keeping_started(&items, &keepers);
		if (!items.buffer)
			return (NULL);
	}
	while (!items.flag)
	{
		items.buffer = core_reading(&items, &keepers, fd);
		if (!items.buffer)
			return (NULL);
	}
	keepers.keep_start += get_line_size(&keepers.reading_buffer
		[keepers.keep_start], keepers.bytes_read - keepers.keep_start);
	return (items.buffer);
}
/*
#include <stdio.h>
void	ft_putline(char *buffer)
{
	size_t	i;

	i = 0;
	while (buffer[i])
		write(1, &buffer[i++], 1);
}

int	main(void)
{
	int		fd;
	char	*buffer;

	fd = open("out.txt", O_RDONLY);
	if (fd < 0)
		write(1, "error\n", 6);
	while ((buffer = get_next_line(fd)))
	{
		ft_putline(buffer);
		free (buffer);
	}
	close (fd);
	return (0);
}
*/