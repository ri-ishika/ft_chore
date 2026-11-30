/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riishika <riishika@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 17:46:38 by riishika          #+#    #+#             */
/*   Updated: 2026/11/30 19:11:00 by riishika         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*uc_dest;
	const unsigned char	*uc_src;
	size_t				i;

	uc_dest = (unsigned char *)dest;
	uc_src = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		uc_dest[i] = uc_src[i];
		i++;
	}
	return (dest);
}

void	*nrealloc(void *ptr, size_t old_size, size_t new_size)
{
	unsigned char	*result;

	result = malloc(new_size);
	if (result == NULL)
		return (NULL);
	if (ptr != NULL)
		ft_memcpy(result, ptr, old_size);
	free(ptr);
	return ((void *)result);
}

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*uc_s;
	unsigned char		uc_c;
	size_t				i;

	uc_s = (const unsigned char *)s;
	uc_c = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		if (*uc_s == uc_c)
			return ((void *)uc_s);
		uc_s++;
		i++;
	}
	return (NULL);
}

void	remove_info(t_buf **infos, int fd)
{
	t_buf	*target;

	while (*infos != NULL && (*infos)->fd != fd)
		infos = &(*infos)->next;
	if (*infos == NULL)
		return ;
	target = *infos;
	*infos = target->next;
	free(target->buf);
	free(target);
}

t_buf	*info_alloc(int fd)
{
	t_buf	*new_info;

	new_info = malloc(sizeof(t_buf));
	if (new_info == NULL)
		return (NULL);
	new_info->buf = malloc(BUFFER_SIZE);
	if (new_info->buf == NULL)
	{
		free(new_info);
		return (NULL);
	}
	new_info->fd = fd;
	new_info->next = NULL;
	new_info->start = 0;
	new_info->end = 0;
	return (new_info);
}
