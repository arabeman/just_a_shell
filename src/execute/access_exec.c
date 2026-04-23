/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   access_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 18:05:29 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/04 15:40:46 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	string_is_empty(char *str)
{
	char	*tmp;

	if (!str || !*str)
		return (0);
	tmp = remove_quotes(str);
	if (tmp && !*tmp)
		return (free(tmp), 1);
	free(tmp);
	return (0);
}

void	set_exit_status(int status, t_cmd *cmd)
{
	t_data	*data;

	data = get_global_data();
	if (data && cmd && !cmd->next)
		data->exit_status = status;
}

int	is_path(char *str)
{
	if (str[0])
	{
		if (str[0] == '/')
			return (1);
	}
	if (str[0] && str[1])
	{
		if (str[0] == '.' && str[1] == '/')
			return (1);
	}
	if (str[0] && str[1] && str[2])
	{
		if (str[0] == '.' && str[1] == '.' && str[2] == '/')
			return (1);
	}
	return (0);
}

static char	*__is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "cd", 3) || !ft_strncmp(cmd, "export", 7)
		|| !ft_strncmp(cmd, "unset", 6) || !ft_strncmp(cmd, "exit", 5)
		|| !ft_strncmp(cmd, "echo", 5) || !ft_strncmp(cmd, "pwd", 4)
		|| !ft_strncmp(cmd, "env", 4))
		return (cmd);
	return (NULL);
}

char	*access_exec(char **path, char *cmd, char **args)
{
	int		i;
	char	*exec;
	char	*tmp;

	i = 0;
	exec = NULL;
	if (__is_builtin(cmd))
		return (ft_strdup(cmd));
	if (!access(cmd, X_OK) && is_path(cmd))
		return (ft_strdup(cmd));
	tmp = ft_strjoin("/", cmd);
	i = 0;
	while (path && path[i])
	{
		exec = ft_strjoin(path[i], tmp);
		if (!access(exec, X_OK))
			return (free(tmp), exec);
		free(exec);
		i++;
	}
	free(tmp);
	(void)args;
	return (NULL);
}
