/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 14:40:01 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 15:38:57 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__signal_handler(int signal)
{
	t_data	*data;

	data = get_global_data();
	if (signal == SIGINT)
	{
		ft_putchar_fd('\n', 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		data->exit_status = 130;
	}
}

void
	init_signal(void)
{
	set_global_bool(false);
	toggle_echoctl(1);
	signal(SIGINT, __signal_handler);
	signal(SIGQUIT, SIG_IGN);
}

void
	ignore_signal(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}
