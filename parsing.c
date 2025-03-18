/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 08:49:03 by salahian          #+#    #+#             */
/*   Updated: 2025/03/01 14:40:49 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**allocate_string(char **s, char *str, char *charset, int count)
{
	int	i;
	int	alpha;

	i = 0;
	alpha = 0;
	while (i < count)
	{
		alpha = count_alpha(str, charset);
		str += alpha + 1;
		s[i] = ft_calloc(sizeof(char), (alpha + 1));
		if (s[i] == NULL)
			return (free_all(s), NULL);
		i++;
	}
	s[i] = NULL;
	return (s);
}

int	parsing_args(t_data *data, int ac, char *av[])
{
	int	i;
	int	h;

	data->input = av[1];
	if (!ft_strncmp(data->input, "here_doc", 9))
	{
		if (!here_doc(av[2]))
			return (0);
		data->here_doc = "/tmp/apah";
	}
	h = (data->here_doc != NULL);
	i = 2 + h;
	while (i < ac - 1)
	{
		data->cmd[i - 2 - h] = ft_calloc(sizeof(t_cmd), 1);
		if (!data->cmd[i - 2 - h])
			return (free_struct(data->cmd, ac - 3 - h), 0);
		init_all(data->cmd[i - 2 - h]);
		data->cmd[i - 2 - h]->cmd = ft_split(av[i], " \t");
		if (!data->cmd[i - 2 - h]->cmd)
			return (free_struct(data->cmd, ac - 3 - h), 0);
		i++;
	}
	data->output = av[ac - 1];
	return (1);
}
