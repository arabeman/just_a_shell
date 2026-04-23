/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dup_redir.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/16 10:33:22 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 16:45:16 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__print_error(char *filename, bool noexec)
{
	if (noexec)
	{
		xprint(2, "minishell: %s: %s\n",
			(void *[]){filename, strerror(errno)});
	}
}

static
int
	__check_fd_value(int fd, char *filename, char **hdfile, bool noexec)
{
	if (fd == -1)
	{
		__print_error(filename, noexec);
		if (!noexec)
			set_global_bool(true);
		if (hdfile)
		{
			free(*hdfile);
			*hdfile = NULL;
		}
		return (-1);
	}
	return (0);
}

static
int
	__check_input_mode(t_redir *tmp, int *fd_in, char **hdfile, bool noexec)
{
	if (!tmp || !fd_in)
		return (-1);
	if (tmp->type == INPUT)
	{
		*fd_in = open(tmp->name, O_RDONLY);
		if (__check_fd_value(*fd_in, tmp->name, hdfile, noexec) == -1)
			return (-1);
		dup2(*fd_in, STDIN_FILENO);
		close(*fd_in);
	}
	if (tmp->type == HEREDOC)
	{
		*fd_in = open(*hdfile, O_RDONLY);
		if (__check_fd_value(*fd_in, tmp->name, hdfile, noexec) == -1)
			return (-1);
		dup2(*fd_in, STDIN_FILENO);
		close(*fd_in);
	}
	return (0);
}

static
int
	__check_output_mode(t_redir *tmp, int *fd_out, char **hdfile, bool noexec)
{
	if (!tmp || !fd_out)
		return (-1);
	if (tmp->type == OUTPUT)
	{
		*fd_out = open(tmp->name, O_CREAT | O_WRONLY | O_TRUNC, 0644);
		if (__check_fd_value(*fd_out, tmp->name, hdfile, noexec) == -1)
			return (-1);
		dup2(*fd_out, STDOUT_FILENO);
		close(*fd_out);
	}
	if (tmp->type == APPEND)
	{
		*fd_out = open(tmp->name, O_CREAT | O_WRONLY | O_APPEND, 0644);
		if (__check_fd_value(*fd_out, tmp->name, hdfile, noexec))
			return (-1);
		dup2(*fd_out, STDOUT_FILENO);
		close(*fd_out);
	}
	return (0);
}

void
	dup_redir(t_cmd *cmd, t_redir **output, bool noexec)
{
	char	*hdfile;
	t_redir	*tmp;
	int		fd_out;
	int		fd_in;

	if (!(*output))
		return ;
	tmp = *output;
	set_global_bool(false);
	hdfile = hd_filename(cmd);
	while (tmp)
	{
		if (__check_input_mode(tmp, &fd_in, &hdfile, noexec) == -1)
			return ;
		if (__check_output_mode(tmp, &fd_out, &hdfile, noexec) == -1)
			return ;
		tmp = tmp->next;
	}
	free(hdfile);
}
