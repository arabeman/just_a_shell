/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 07:08:15 by nrabarij          #+#    #+#             */
/*   Updated: 2024/11/01 10:31:15 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__search_and_execute(char **args)
{
	if (!ft_strncmp(args[0], "echo", 5))
		return (b_echo(args));
	else if (!ft_strncmp(args[0], "cd", 3))
		return (b_cd(args));
	else if (!ft_strncmp(args[0], "pwd", 4))
		return (b_pwd(args));
	else if (!ft_strncmp(args[0], "env", 4))
		return (b_env(args));
	else if (!ft_strncmp(args[0], "exit", 5))
		return (b_exit(args));
	else if (!ft_strncmp(args[0], "export", 7))
		return (b_export(args));
	else if (!ft_strncmp(args[0], "unset", 6))
		return (b_unset(args));
	return (127);
}

static
void
	__exec_builtin_pipe(t_data *data, t_cmd *cmd, int **fd)
{
	int		exit_status;
	char	**args;

	exit_status = 0;
	cmd->pid = fork();
	if (cmd->pid == 0)
	{
		dup_pipe(cmd, fd);
		dup_redir(cmd, &cmd->redir, false);
		if (get_global_bool())
		{
			free_minishell(data);
			exit(1);
		}
		args = cmd->args;
		if (!args || !args[0])
			return ;
		exit_status = __search_and_execute(args);
		free_minishell(data);
		exit(exit_status);
	}
}

void
	exec_builtin(t_data *data, t_cmd *cmd, int **fd)
{
	int		current_exit_status;
	char	**args;

	if (number_of_cmd(&data->cmd) != 1)
	{
		__exec_builtin_pipe(data, cmd, fd);
		return ;
	}
	dup_redir(cmd, &cmd->redir, false);
	if (get_global_bool())
	{
		data->exit_status = 1;
		return ;
	}
	current_exit_status = data->exit_status;
	args = cmd->args;
	if (!args || !args[0])
		return ;
	data->exit_status = __search_and_execute(args);
	if (cmd->id != number_of_cmd(&data->cmd) - 1)
		data->exit_status = current_exit_status;
}
