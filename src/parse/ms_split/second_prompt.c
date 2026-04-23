/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   second_prompt.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 14:50:56 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 11:44:40 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

static
void
	__new_user_input(t_data *data, char *input)
{
	char	*input_with_space;

	input_with_space = ft_strjoin(" ", input);
	data->user_input = realloc_and_join(data->user_input, input_with_space);
	free(input_with_space);
	parse_and_execute(data);
}

void
	second_prompt(t_data *data)
{
	char	*input;

	init_second_prompt_signal();
	input = readline("> ");
	if (input)
	{
		if (ft_strcmp(input, "> ^C"))
		{
			if (!input[0])
				second_prompt(data);
			else
				__new_user_input(data, input);
		}
		free(input);
	}
	else
	{
		ft_putstr_fd("minishell: syntax error: unexpected end of file\n", 2);
		free(data->user_input);
		free_minishell(data);
		exit(2);
	}
}
