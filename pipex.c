/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 15:42:07 by salahian          #+#    #+#             */
/*   Updated: 2025/03/01 11:17:47 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_putstr(char *s, int fd)
{
	write(fd, s, ft_strlen(s));
}

int	main(int ac, char *av[], char *envp[])
{
	t_data	data;
	int		d;
	int		is_heredoc;

	if (ac < 5)
		return (ft_putstr("Error:\nNeeds more arguments!", 2), 1);
	is_heredoc = ft_strncmp("here_doc", av[1], 9) == 0;
	if (is_heredoc && ac < 6)
		return (ft_putstr("Error:\nNeeds more arguments!", 2), 1);
	init_data(&data);
	data.cmd = malloc(sizeof(t_cmd *) * (ac - 3 - is_heredoc));
	if (!data.cmd)
		return (1);
	if (!parsing_args(&data, ac, av))
		return (1);
	data.nbr_args = ac - 3 - is_heredoc;
	data.envp = envp;
	d = main_function(&data);
	if (d != 0)
		return (free_struct(data.cmd, ac - 3 - is_heredoc), d);
	free_struct(data.cmd, ac - 3 - is_heredoc);
	return (0);
}
