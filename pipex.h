/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salahian <salahian@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 15:38:21 by salahian          #+#    #+#             */
/*   Updated: 2025/03/01 16:52:24 by salahian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "get_next_line.h"
# include <errno.h>
# include <fcntl.h>
# include <stdint.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_cmd
{
	char	**cmd;
	char	*path;
	pid_t	pid;
	int		exit_status;
}			t_cmd;

typedef struct s_data
{
	t_cmd	**cmd;
	int		nbr_args;
	int		fd;
	char	**envp;
	char	*input;
	char	*output;
	char	*here_doc;
}			t_data;

//		get_path
int			check_the_path(t_data *data, t_cmd *cmd);
char		**get_the_path(char *envp[]);
int			is_the_path_valid(t_cmd *cmd);

//		init_data
void		init_data(t_data *d);
void		init_all(t_cmd *cmd);

//		exit_code
int			wait_all(t_data *data);
void		ft_exit(t_data *data, int ex, char *msg);

char		**ft_split(char *str, char *charset);
int			parsing_args(t_data *data, int ac, char *av[]);
void		free_all(char **p);
void		free_struct(t_cmd **cmd, int ac);
char		*ft_strjoin(char const *s1, char const *s2);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
void		*ft_calloc(size_t count, size_t size);
void		init_all(t_cmd *cmd);
int			main_function(t_data *data);
char		*ft_substr(char const *s, unsigned int start, size_t len);
size_t		ft_strlen(const char *s);
char		*ft_strdup(const char *s1);
void		ft_putstr(char *s, int fd);
int			here_doc(char *delimiter);
char		*ft_strchr(const char *s, int c);
char		**allocate_string(char **s, char *str, char *charset, int count);
int			count_alpha(char *str, char *sep);

#endif