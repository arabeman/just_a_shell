/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 07:49:42 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/04 15:46:04 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
char *
	__is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "cd", 3) || !ft_strncmp(cmd, "export", 7)
		|| !ft_strncmp(cmd, "unset", 6) || !ft_strncmp(cmd, "exit", 5)
		|| !ft_strncmp(cmd, "echo", 5)
		|| !ft_strncmp(cmd, "pwd", 4)
		|| !ft_strncmp(cmd, "env", 4))
		return (cmd);
	return (NULL);
}

static
void
	__wait_child(t_data *data)
{
	int		status;
	t_cmd	*cmd;

	cmd = data->cmd;
	while (cmd)
	{
		if (cmd->pid != -5)
		{
			waitpid(cmd->pid, &status, 0);
			if (WIFEXITED(status) && !cmd->next)
				data->exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status) && !cmd->next)
				data->exit_status = 128 + WTERMSIG(status);
		}
		cmd = cmd->next;
	}
}

static
void
	__check_command(t_cmd *cmd)
{
	char	**args;
	char	**new;
	int		i;

	new = NULL;
	args = cmd->args;
	if (!args || !args[0])
		return ;
	i = 0;
	while (args[i] && !args[i][0])
		i++;
	while (args[i])
	{
		new = ft_tab_add_back(new, args[i]);
		i++;
	}
	ft_free_tab(args);
	cmd->args = new;
}

int
	__handle_empty_cmd(t_data *data, t_cmd **cmd, char **args)
{
	if (!cmd || !args || !*args)
		return (0);
	if (string_is_empty(*args))
	{
		xprint(2, "minishell: : command not found\n", NULL);
		*cmd = (*cmd)->next;
		if (!(*cmd))
			data->exit_status = 127;
		return (1);
	}
	while (*args)
	{
		if (string_is_empty(*args))
			ft_bzero(*args, ft_strlen(*args));
		args++;
	}
	return (0);
}

void
	execute(t_data *data)
{
	t_cmd	*cmd;
	int		**fd;

	if (!data->cmd)
		return ;
	fd = NULL;
	if (data->pipes)
		fd = data->pipes;
	cmd = data->cmd;
	while (cmd)
	{
		dup_redir(cmd, &cmd->redir, true);
		restore_std(data);
		__check_command(cmd);
		if (__handle_empty_cmd(data, &cmd, cmd->args))
			continue ;
		if (cmd->args && cmd->args[0] && __is_builtin(cmd->args[0]))
			exec_builtin(data, cmd, fd);
		else
			exec_cmd(data, cmd, fd);
		cmd = cmd->next;
	}
	if (number_of_cmd(&data->cmd) != 1)
		close_pipe(fd);
	__wait_child(data);
}
