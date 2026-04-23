/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signal.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/07 14:03:34 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/01 14:58:14 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__hd_signal_handler(int signal)
{
	if (signal == SIGINT)
	{
		set_global_bool(true);
		write(1, "^C\n", 3);
	}
}

void
	init_heredoc_signal(void)
{
	struct sigaction	sa;

	sa.sa_handler = __hd_signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	toggle_echoctl(0);
}
