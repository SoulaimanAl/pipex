/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 16:55:00 by salahian          #+#    #+#             */
/*   Updated: 2025/03/02 11:52:21 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*build_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*full_path;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full_path = ft_strjoin(tmp, cmd);
	free(tmp);
	return (full_path);
}

int	check_the_path(t_data *data, t_cmd *cmd)
{
	int		i;
	char	**path;
	char	*s;

	path = get_the_path(data->envp);
	if (!path)
		ft_exit(data, 127, cmd->cmd[0]);
	i = 0;
	while (path[i])
	{
		s = build_path(path[i], cmd->cmd[0]);
		if (!s)
			break ;
		if (!access(s, X_OK))
			return (cmd->path = ft_strdup(s), free(s), free_all(path), 1);
		free(s);
		i++;
	}
	free_all(path);
	return (0);
}

char	**get_the_path(char *envp[])
{
	int		i;
	char	*s;
	char	*tmp;
	char	**p;

	i = 0;
	s = NULL;
	p = NULL;
	while (envp && envp[i])
	{
		if (!ft_strncmp("PATH=", envp[i], 5))
		{
			tmp = s;
			s = ft_strjoin(s, &(envp[i][5]));
			if (!s)
				return (free(tmp), NULL);
			free(tmp);
			p = ft_split(s, ":");
			free(s);
			break ;
		}
		i++;
	}
	return (p);
}

int	checks_all_paths(char **path, char *s, int max)
{
	int	i;

	i = 0;
	while (path[i])
	{
		if (!ft_strncmp(path[i], s, max))
			return (1);
		i++;
	}
	return (0);
}

int	is_the_path_valid(t_cmd *cmd)
{
	if (cmd->cmd[0][0] == '.' || ft_strchr(cmd->cmd[0], '/'))
	{
		cmd->path = ft_strdup(cmd->cmd[0]);
		if (!cmd->path)
			return (0);
		return (1);
	}
	return (0);
}
