/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leomiran <leomiran@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:40:11 by leomiran          #+#    #+#             */
/*   Updated: 2026/12/08 13:40:14 by leomiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	t_items				items;
	static t_keep_items	keepers[10240];

	if (fd < 0 || fd >= 10240 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!keepers[fd].reading_buffer)
	{
		keepers[fd].reading_buffer = malloc(BUFFER_SIZE * sizeof(char));
		if (!keepers[fd].reading_buffer)
			return (NULL);
	}
	items = (t_items){0};
	items.buffer = malloc(1);
	if (!items.buffer)
		return (NULL);
	items.buffer[0] = '\0';
	if (!resolving_counting(&keepers[fd], &items, fd))
		return (NULL);
	if (!keepers[fd].keep_start)
	{
		free (keepers[fd].reading_buffer);
		keepers[fd].reading_buffer = NULL;
	}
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
	int		fd1;
	int		fd2;
	char	*buffer;

	fd1 = open("out.txt", O_RDONLY);
	if (fd1 < 0)
		write(1, "error\n", 6);
	while ((buffer = get_next_line(fd1)))
	{
		ft_putline(buffer);
		free (buffer);
	}
	fd2 = open("out2.txt", O_RDONLY);
	if (fd2 < 0)
		write(1, "error\n", 6);
	while ((buffer = get_next_line(fd2)))
	{
		ft_putline(buffer);
		free (buffer);
	}
	close (fd1);
	close (fd2);
	return (0);
}*/
