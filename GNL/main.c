/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riishika <riishika@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 18:51:30 by riishika          #+#    #+#             */
/*   Updated: 2026/11/30 15:31:06 by riishika         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	open_fd(const char *file, int *dest_fd)
{
	*dest_fd = open(file, O_RDONLY);
	if (*dest_fd < 0)
	{
		printf("error in opening file: %s\n", file);
		return (ERROR);
	}
	return (CONTINUE);
}

void	read_file(const char *file, int fd)
{
	size_t	what_line;
	char	*cur_line;

	what_line = 0;
	cur_line = get_next_line(fd);
	while (cur_line != NULL)
	{
		printf("%s line %zu : %s", file, what_line, cur_line);
		free(cur_line);
		cur_line = get_next_line(fd);
		what_line++;
	}
	printf("<file end>\n");
}

int	main(void)
{
	int	readme_fd;
	int	empty_fd;

	if (open_fd("README.md", &readme_fd) == ERROR)
		return (1);
	if (open_fd("empty.txt", &empty_fd) == ERROR)
	{
		close(readme_fd);
		return (1);
	}
	printf("---start---\n\n");
	printf("README.md start\n\n");
	read_file("README.md", readme_fd);
	printf("\nREADME.md end\n\n");
	printf("empty.txt start\n\n");
	read_file("empty.txt", empty_fd);
	printf("\nempty.txt end\n\n");
	printf("----end----\n");
	close(readme_fd);
	close(empty_fd);
	return (0);
}
