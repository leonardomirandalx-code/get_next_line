#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

typedef struct s_items
{
	char	*buffer;
	size_t	line_size;
	int	offset;//nome errado, ve o bytes lidos - mudar
	int	flag;
}	t_items;

//cabe um ENUM

char	*get_next_line(int fd);


#endif
