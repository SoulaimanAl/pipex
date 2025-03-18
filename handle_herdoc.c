/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_herdoc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 13:37:46 by salahian          #+#    #+#             */
/*   Updated: 2025/03/02 11:47:39 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (0);
}

int	here_doc(char *delimiter)
{
	char	*line;
	int		fd;

	fd = open("/tmp/apah", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (0);
	line = NULL;
	ft_putstr("heredoc> ", 1);
	while (1)
	{
		line = get_next_line(0);
		if (line)
		{
			if (ft_strncmp(line, delimiter, ft_strlen(delimiter)) == 0
				&& line[ft_strlen(delimiter)] == '\n' && ft_strlen(line) != 2)
				break ;
			write(fd, line, ft_strlen(line));
			if (line[ft_strlen(line) - 1] == '\n')
				ft_putstr("heredoc> ", 1);
			free(line);
		}
	}
	free(line);
	close(fd);
	return (1);
}
