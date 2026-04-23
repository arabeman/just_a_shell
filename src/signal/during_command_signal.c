/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   during_command_signal.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 14:40:01 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 11:28:43 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void
	during_command_signal(int signal)
{
	if (signal == SIGINT)
		ft_putstr_fd("\n", 1);
	if (signal == SIGQUIT)
		ft_putstr_fd("Quit (core dumped)\n", 1);
}

bool
	is_minishell(char *exec)
{
	const char	*minishell;
	int			i;
	int			j;

	minishell = "/minishell";
	i = ft_strlen(minishell) - 1;
	j = ft_strlen(exec) - 1;
	while (minishell[i] != 47 && j >= 0)
	{
		if (minishell[i] != exec[j])
			return (false);
		i--;
		j--;
	}
	return (true);
}

void
	init_signal_command(char *exec)
{
	if (is_minishell(exec))
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
	}
	else
	{
		signal(SIGINT, during_command_signal);
		signal(SIGQUIT, during_command_signal);
	}
}
