/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_func.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 11:31:29 by salahian          #+#    #+#             */
/*   Updated: 2025/03/03 15:38:03 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	parent(int *old_fd, int *fd)
{
	if (*old_fd >= 0)
		close(*old_fd);
	*old_fd = fd[0];
	close(fd[1]);
}

void	redirect_out(t_data *data, char *output)
{
	int	fd;

	if (data->here_doc)
		fd = open(output, O_CREAT | O_APPEND | O_WRONLY, 0777);
	else
		fd = open(output, O_CREAT | O_TRUNC | O_WRONLY, 0777);
	if (fd == -1)
		ft_exit(data, 1, output);
	dup2(fd, 1);
	close(fd);
}

void	redirect_inp(t_data *data, char *input)
{
	int	fd;

	if (data->here_doc)
	{
		fd = open(data->here_doc, O_RDONLY);
		if (fd == -1)
			ft_exit(data, 1, input);
	}
	else
	{
		fd = open(input, O_RDONLY);
		if (fd == -1)
			ft_exit(data, 1, input);
	}
	dup2(fd, 0);
	close(fd);
}

void	child(t_data *data, int *fd, int *old_fd, int i)
{
	int	d;

	d = 0;
	if (i + 1 == data->nbr_args)
		redirect_out(data, data->output);
	else
		dup2(fd[1], 1);
	close(fd[1]);
	if (i == 0)
		redirect_inp(data, data->input);
	else
		dup2(*old_fd, 0);
	close(*old_fd);
	d = is_the_path_valid(data->cmd[i]);
	if (!d)
	{
		if (!check_the_path(data, data->cmd[i]))
			ft_exit(data, 127, data->cmd[i]->cmd[0]);
	}
	execve(data->cmd[i]->path, data->cmd[i]->cmd, data->envp);
	if (data->cmd[i]->cmd[0][0] == '.')
		ft_exit(data, 126, data->cmd[i]->cmd[0]);
	ft_exit(data, 1, data->cmd[i]->cmd[0]);
}

int	main_function(t_data *data)
{
	int	i;
	int	fd[2];
	int	old_fd;

	old_fd = -1;
	i = 0;
	while (i < data->nbr_args)
	{
		if (i != data->nbr_args - 1)
		{
			if (pipe(fd) == -1)
				return (1);
		}
		data->cmd[i]->pid = fork();
		if (data->cmd[i]->pid == -1)
			return (1);
		if (data->cmd[i]->pid == 0)
			child(data, fd, &old_fd, i);
		else
			parent(&old_fd, fd);
		i++;
	}
	return (wait_all(data));
}
