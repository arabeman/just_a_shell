/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 08:03:35 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 14:58:17 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void
	init_pipe(t_data *data, t_cmd **cmds)
{
	int		cmd_number;
	int		i;

	if (!(*cmds))
		return ;
	cmd_number = number_of_cmd(cmds);
	data->pipes = NULL;
	if (cmd_number > 1)
	{
		data->pipes = ft_calloc(cmd_number, sizeof(int *));
		i = 0;
		while (i < cmd_number - 1)
		{
			data->pipes[i] = ft_calloc(2, sizeof(int));
			pipe(data->pipes[i]);
			i++;
		}
	}
}

void
	close_pipe(int **fd)
{
	int	i;

	i = 0;
	while (fd[i])
	{
		close(fd[i][0]);
		close(fd[i][1]);
		i++;
	}
}

void
	free_pipe(t_data *data)
{
	int	i;

	if (!data->pipes)
		return ;
	i = 0;
	while (data->pipes[i])
	{
		free(data->pipes[i]);
		i++;
	}
	free(data->pipes);
	data->pipes = NULL;
}

void
	dup_pipe(t_cmd *cmd, int **fd)
{
	if (!cmd)
		return ;
	if (cmd->id == 0)
	{
		dup2(fd[cmd->id][1], STDOUT_FILENO);
	}
	else if (cmd->id != 0 && cmd->next)
	{
		dup2(fd[cmd->prev->id][0], STDIN_FILENO);
		dup2(fd[cmd->id][1], STDOUT_FILENO);
	}
	else
	{
		dup2(fd[cmd->prev->id][0], STDIN_FILENO);
	}
	close_pipe(fd);
}
