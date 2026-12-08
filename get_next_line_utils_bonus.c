/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leomiran <leomiran@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:40:45 by leomiran          #+#    #+#             */
/*   Updated: 2026/12/08 13:40:47 by leomiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	get_line_size(char *line, int bytes_read)
{
	int	i;

	i = 0;
	while (i < bytes_read)
	{
		if (line[i] == '\n')
			return (i + 1);
		i++;
	}
	return (i);
}

char	*ft_strjoin(t_items *items, int bytes_read, char *reading_buffer)
{
	int		s;
	int		d;
	int		i;
	char	*new_buffer;

	new_buffer = malloc (items->line_size + 1);
	if (!new_buffer)
	{
		free (items->buffer);
		return (NULL);
	}
	s = 0;
	d = 0;
	i = 0;
	while (items->buffer[d])
		new_buffer[i++] = items->buffer[d++];
	while (s < bytes_read && !items->flag)
	{
		if (reading_buffer[s] == '\n')
			items->flag = 1;
		new_buffer[i++] = reading_buffer[s++];
	}
	new_buffer[i] = '\0';
	free (items->buffer);
	return (new_buffer);
}

char	*core_reading(t_items *items, t_keep_items *keepers, int fd)
{
	keepers->bytes_read = read(fd, keepers->reading_buffer, BUFFER_SIZE);
	keepers->keep_start = 0;
	if (keepers->bytes_read < 0)
		return (free(items->buffer), NULL);
	else if (!keepers->bytes_read)
	{
		if (!items->buffer[0])
			return (free(items->buffer), NULL);
		items->flag = 2;
	}
	items->line_size += get_line_size(
			keepers->reading_buffer, keepers->bytes_read);
	items->buffer = ft_strjoin(
			items, keepers->bytes_read, keepers->reading_buffer);
	if (!items->buffer)
		return (NULL);
	return (items->buffer);
}

char	*keeping_started(t_items *items, t_keep_items *keepers)
{
	items->line_size = get_line_size(
			&keepers->reading_buffer[keepers->keep_start],
			keepers->bytes_read - keepers->keep_start);
	items->buffer = ft_strjoin(items, keepers->bytes_read - keepers->keep_start,
			&keepers->reading_buffer[keepers->keep_start]);
	if (!items->buffer)
		return (NULL);
	return (items->buffer);
}

int	resolving_counting(t_keep_items *keepers, t_items *items, int fd)
{
	if (keepers->keep_start)
	{
		keeping_started(items, keepers);
		if (!items->buffer)
		{
			free (keepers->reading_buffer);
			keepers->reading_buffer = NULL;
			return (0);
		}
	}
	while (!items->flag)
	{
		items->buffer = core_reading(items, keepers, fd);
		if (!items->buffer)
		{
			free (keepers->reading_buffer);
			keepers->reading_buffer = NULL;
			return (0);
		}
	}
	keepers->keep_start += get_line_size(&keepers->reading_buffer
		[keepers->keep_start],
			keepers->bytes_read - keepers->keep_start);
	return (1);
}
