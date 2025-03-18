/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_code.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 16:59:28 by salahian          #+#    #+#             */
/*   Updated: 2025/03/01 16:54:49 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_strdup(const char *s1)
{
	char	*s;
	size_t	i;

	i = ft_strlen(s1);
	s = malloc(sizeof(char) * (i + 1));
	if (s == NULL)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		s[i] = s1[i];
		i++;
	}
	s[i] = '\0';
	return (s);
}

size_t	ft_strcpy(char *dst, const char *src)
{
	size_t	i;

	i = 0;
	while ((src[i]))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (i);
}

void	format_error_message(char *msg, int ex, char *buffer)
{
	char	*s;
	int		i;
	int		j;

	ft_strcpy(buffer, "pipex: ");
	i = ft_strlen(buffer);
	j = 0;
	if (ex < 126)
	{
		s = strerror(errno);
		while (s[j])
			buffer[i++] = s[j++];
	}
	else
	{
		ft_strcpy(buffer + i, "command not found");
		i += ft_strlen("command not found");
	}
	buffer[i++] = ':';
	buffer[i++] = ' ';
	ft_strcpy(buffer + i, msg);
	buffer[i + ft_strlen(msg)] = '\n';
	buffer[i + ft_strlen(msg) + 1] = '\0';
}

void	ft_exit(t_data *data, int ex, char *msg)
{
	char	error_msg[256];

	if (msg)
	{
		format_error_message(msg, ex, error_msg);
		ft_putstr(error_msg, 2);
	}
	free_struct(data->cmd, data->nbr_args);
	exit(ex);
}

int	wait_all(t_data *data)
{
	int	i;
	int	status;

	i = 0;
	status = 0;
	while (i < data->nbr_args)
	{
		if (waitpid(data->cmd[i]->pid, &status, 0) == -1)
			return (1);
		if (WIFEXITED(status))
			data->cmd[i]->exit_status = WEXITSTATUS(status);
		i++;
	}
	return (data->cmd[i - 1]->exit_status);
}
