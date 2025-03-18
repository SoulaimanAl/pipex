/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 16:58:18 by salahian          #+#    #+#             */
/*   Updated: 2025/03/01 08:20:35 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	init_all(t_cmd *cmd)
{
	cmd->cmd = 0;
	cmd->path = 0;
	cmd->pid = 0;
	cmd->exit_status = 0;
}

void	init_data(t_data *d)
{
	d->nbr_args = 0;
	d->input = NULL;
	d->output = NULL;
	d->here_doc = NULL;
	d->fd = -1;
}

void	free_all(char **p)
{
	int	i;

	i = 0;
	while (p[i])
	{
		free(p[i]);
		i++;
	}
	free(p);
}

void	free_struct(t_cmd **cmd, int ac)
{
	int	i;

	i = 0;
	while (i < ac)
	{
		if (cmd[i]->cmd)
			free_all(cmd[i]->cmd);
		if (cmd[i]->path)
			free(cmd[i]->path);
		free(cmd[i]);
		i++;
	}
	free(cmd);
}
