#include "get_next_line.h"
#include <stdio.h>

int	get_line_size(char *line, int offset)
{
	int	i;

	i = 0;
	while (i < offset && line[i])
	{
		if (line[i] == '\n')
			return (i + 1);
		i++;
	}
	return (i);
}

void	ft_putline(char *buffer)
{
	size_t	i;

	i = 0;
	while (buffer[i])
		write(1, &buffer[i++], 1);
}

char	*ft_strjoin(t_items *items, char *reading_buffer)
{
	int	s;
	int	d;
	int	i;
	char	*new_buffer;

	new_buffer = malloc (items->line_size + 1);
	if (!new_buffer)
		return (NULL);
	s = 0;
	d = 0;
	i = 0;
	while (items->buffer[d])
		new_buffer[i++] = items->buffer[d++];
	while (s < items->offset && reading_buffer[s] && !items->flag)
	{
		if (reading_buffer[s] == '\n' || reading_buffer[s] == '\0')
			items->flag = 1;
		new_buffer[i++] = reading_buffer[s++];
	}
	new_buffer[i] = '\0';
	free (items->buffer);
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	t_items	items;
	static char	reading_buffer[BUFFER_SIZE];

	items = (t_items){0};
	items.buffer = malloc(1);
	if (!items.buffer)
		return (NULL);
	items.buffer[0] = '\0';
	items.offset = 1;
	items.line_size = 0;
	while (items.offset > 0 && !items.flag)
	{
		items.offset = read(fd, reading_buffer, BUFFER_SIZE);
		if (items.offset < 0)
			return (free(items.buffer), NULL);
		items.line_size += get_line_size(reading_buffer, items.offset);
		items.buffer = ft_strjoin(&items, reading_buffer);
	}
	return (items.buffer);
}

int	main(void)
{
	int		fd;
	char	*buffer;

	fd = open("out.txt", O_RDONLY);
	if (fd < 0)
		write(1, "error\n", 6);
	buffer = get_next_line(fd);
		ft_putline(buffer);
	free (buffer);
	buffer = get_next_line(fd);
		ft_putline(buffer);
	close (fd);
	free (buffer);
	return (0);
}