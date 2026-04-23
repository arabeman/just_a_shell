/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 09:57:42 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/07 08:20:08 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__exit_if_get_global_bool_is_true(t_data *data, char *exec)
{
	if (get_global_bool())
	{
		free(exec);
		free_minishell(data);
		exit(1);
	}
}

static
void
	__exit_if_cmd_is_empty(t_data *data, t_cmd *cmd, char *exec)
{
	if (!cmd->args[0][0])
	{
		free(exec);
		free_minishell(data);
		exit(0);
	}
}

static
void
	__exec_and_free(char *exec, t_cmd *cmd, char **env)
{
	int		status;
	t_data	*data;

	status = 0;
	data = get_global_data();
	close_std(data);
	if (execve(exec, cmd->args, env) == -1)
	{
		ft_putstr_fd("minishell: ", 2);
		if (exec[0] == '/' || (exec[0] == '.' && exec[1] && (exec[1] == '/'
					|| (exec[1] == '.' && exec[2] && exec[2] == '/'))))
		{
			ft_putstr_fd(exec, 2);
			ft_putstr_fd(": Is a directory\n", 2);
		}
		else
			perror(exec);
		status = 126;
	}
	free(exec);
	ft_free_tab(env);
	free_minishell(data);
	exit(status);
}

static
void
	__print_error(t_cmd *cmd)
{
	if (get_global_bool())
		return (set_global_bool(false));
	if (is_path(cmd->args[0]))
	{
		if (access(cmd->args[0], F_OK) != 0)
		{
			xprint(2, "minishell: %s: No such file or directory\n",
				(void *[]){cmd->args[0]});
			set_exit_status(127, cmd);
		}
		else if (access(cmd->args[0], X_OK) != 0)
		{
			xprint(2, "minishell: %s: Permission denied\n",
				(void *[]){cmd->args[0]});
			set_exit_status(126, cmd);
		}
	}
	else
	{
		xprint(2, "minishell: %s: command not found\n",
			(void *[]){cmd->args[0]});
		set_exit_status(127, cmd);
	}
}

void	exec_cmd(t_data *data, t_cmd *cmd, int **fd)
{
	char	*exec;
	char	**env;

	if (cmd->args)
	{
		exec = access_exec(data->path, cmd->args[0], cmd->args);
		if (exec)
		{
			init_signal_command(exec);
			cmd->pid = fork();
			if (cmd->pid == 0)
			{
				if (number_of_cmd(&data->cmd) != 1)
					dup_pipe(cmd, fd);
				dup_redir(cmd, &cmd->redir, false);
				__exit_if_cmd_is_empty(data, cmd, exec);
				__exit_if_get_global_bool_is_true(data, exec);
				env = char_array_env(data->env);
				__exec_and_free(exec, cmd, env);
			}
			free(exec);
		}
		else
			__print_error(cmd);
	}
}
