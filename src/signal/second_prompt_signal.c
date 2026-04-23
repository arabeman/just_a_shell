/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   second_prompt_signal.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/13 18:51:43 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 15:38:09 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__sp_event(void)
{
	return (0);
}

static
void
	__handle_sigint(int signum)
{
	(void)signum;
	rl_replace_line("> ^C", 0);
	rl_redisplay();
	rl_done = 1;
}

void
	init_second_prompt_signal(void)
{
	set_global_bool(false);
	rl_event_hook = __sp_event;
	toggle_echoctl(0);
	signal(SIGINT, __handle_sigint);
}
