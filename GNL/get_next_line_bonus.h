/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riishika <riishika@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 17:46:55 by riishika          #+#    #+#             */
/*   Updated: 2026/11/30 19:10:27 by riishika         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

# define CONTINUE 1
# define END 0
# define ERROR -1

# define SYSCALL_MAX 0x7ffff000

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

typedef struct s_buf
{
	int				fd;
	unsigned char	*buf;
	size_t			start;
	size_t			end;
	struct s_buf	*next;
}	t_buf;

typedef struct s_result
{
	unsigned char	*line;
	size_t			len;
}	t_result;

char	*get_next_line(int fd);

void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*nrealloc(void *ptr, size_t old_size, size_t new_size);
void	*ft_memchr(const void *s, int c, size_t n);
void	remove_info(t_buf **infos, int fd);
t_buf	*info_alloc(int fd);

#endif
