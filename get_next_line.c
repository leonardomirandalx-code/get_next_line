#include "get_next_line.h"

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

char	*ft_strjoin(char *new_read, char *old_buffer, int line_size , int offset)
{
	int	s;
	int	d;
	int	i;
	char	*new_buffer;

	new_buffer = malloc (line_size + 1);
	if (!new_buffer)
		return (NULL);
	s = 0;
	d = 0;
	i = 0;
	while (old_buffer[d])
		new_buffer[i++] = old_buffer[d++];
	while (s < offset && new_read[s] && new_read[s] != '\n')
		new_buffer[i++] = new_read[s++];
	new_buffer[i] = '\0';
	free (old_buffer);
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	char	reading_buffer[BUFFER_SIZE];
	char	*buffer;
	size_t	line_size;
	int		offset;

	buffer = malloc(1);
	if (!buffer)
		return (NULL);
	buffer[0] = '\0';
	offset = 1;
	line_size = 0;
	while (offset > 0)
	{
		offset = read(fd, reading_buffer, BUFFER_SIZE);
		if (offset < 0)
			return (free(buffer), NULL);
		line_size += get_line_size(reading_buffer, offset);
		buffer = ft_strjoin(reading_buffer, buffer, line_size, offset);
	}
	return (buffer);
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
	close (fd);
	free (buffer);
	return (0);
}