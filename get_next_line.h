/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leomiran <leomiran@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 04:05:06 by leomiran          #+#    #+#             */
/*   Updated: 2026/12/08 04:05:07 by leomiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE

#  define BUFFER_SIZE 42

# endif

typedef struct s_items
{
	char	*buffer;
	size_t	line_size;
	int		flag;
}	t_items;

typedef struct s_keep_items
{
	char	reading_buffer[BUFFER_SIZE];
	int		bytes_read;
	int		keep_start;
}	t_keep_items;

char	*get_next_line(int fd);
char	*core_reading(t_items *items, t_keep_items *keepers, int fd);
int		get_line_size(char *line, int bytes_read);
char	*ft_strjoin(t_items *items, int bytes_read, char *reading_buffer);
char	*keeping_started(t_items *items, t_keep_items *keepers);

#endif
