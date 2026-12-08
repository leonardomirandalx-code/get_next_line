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

#ifndef GET_NEXT_LINE_BONUS_H

# define GET_NEXT_LINE_BONUS_H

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
	char	*reading_buffer;
	int		bytes_read;
	int		keep_start;
}	t_keep_items;

char	*get_next_line(int fd);
char	*core_reading(t_items *items, t_keep_items *keepers, int fd);
int		get_line_size(char *line, int bytes_read);
char	*ft_strjoin(t_items *items, int bytes_read, char *reading_buffer);
char	*keeping_started(t_items *items, t_keep_items *keepers);
int		resolving_counting(t_keep_items *keepers, t_items *items, int fd);

#endif
