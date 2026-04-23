/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/18 19:04:38 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 11:27:59 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int
	main(int ac, char **av, char **en)
{
	t_data	*d;

	(void)ac, (void)av;
	d = get_global_data();
	if (init_minishell(d, en))
		return (1);
	while (1)
	{
		init_signal();
		d->user_input = readline("msh$ ");
		if (!d->user_input)
			return (free_minishell(d), ft_putendl_fd("exit", 1),
				d->exit_status);
		parse_and_execute(d);
		free(d->user_input);
	}
	free_minishell(d);
	return (d->exit_status);
}
