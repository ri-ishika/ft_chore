/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riishika <riishika@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 17:46:16 by riishika          #+#    #+#             */
/*   Updated: 2026/11/30 19:09:29 by riishika         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static t_buf	*find_info(t_buf **infos, int fd)
{
	t_buf	*cur_info;

	cur_info = *infos;
	while (cur_info != NULL && cur_info->fd != fd)
		cur_info = cur_info->next;
	if (cur_info != NULL)
		return (cur_info);
	cur_info = info_alloc(fd);
	if (cur_info == NULL)
		return (NULL);
	cur_info->next = *infos;
	*infos = cur_info;
	return (cur_info);
}

static int	append(t_buf *buf, t_result *result, size_t n)
{
	unsigned char	*new_line;

	new_line = nrealloc(result->line, result->len, result->len + n + 1);
	if (new_line == NULL)
		return (ERROR);
	result->line = new_line;
	ft_memcpy(result->line + result->len, buf->buf + buf->start, n);
	result->len += n;
	result->line[result->len] = '\0';
	buf->start += n;
	return (CONTINUE);
}

static int	refill(t_buf *buf)
{
	ssize_t	bytes;

	bytes = read(buf->fd, buf->buf, BUFFER_SIZE);
	if (bytes < 0)
		return (ERROR);
	buf->start = 0;
	buf->end = bytes;
	if (bytes == 0)
		return (END);
	else
		return (CONTINUE);
}

static ssize_t	ft_getdelim(t_buf *buf, t_result *result, unsigned char delim)
{
	unsigned char	*d_pos;
	int				status;

	while (1)
	{
		d_pos = ft_memchr(buf->buf + buf->start, delim, buf->end - buf->start);
		if (d_pos != NULL)
			return (append(buf, result, d_pos - (buf->buf + buf->start) + 1));
		if (append(buf, result, buf->end - buf->start) == ERROR)
			return (ERROR);
		status = refill(buf);
		if (status == ERROR)
			return (ERROR);
		if (status == END)
			return (result->len);
	}
}

char	*get_next_line(int fd)
{
	static t_buf	*infos;
	t_buf			*cur_info;
	t_result		result;
	ssize_t			bytes;

	if (BUFFER_SIZE <= 0 || SYSCALL_MAX < BUFFER_SIZE || fd < 0)
		return (NULL);
	cur_info = find_info(&infos, fd);
	if (cur_info == NULL)
		return (NULL);
	result.line = NULL;
	result.len = 0;
	bytes = ft_getdelim(cur_info, &result, '\n');
	if (bytes <= 0)
	{
		free(result.line);
		remove_info(&infos, fd);
		return (NULL);
	}
	return ((char *)result.line);
}
