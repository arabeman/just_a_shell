/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/29 14:25:08 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/04 15:18:06 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__save_std(t_data *data)
{
	data->std_in = dup(STDIN_FILENO);
	data->std_out = dup(STDOUT_FILENO);
}

static
int
	__quote_is_valid(t_data *data, char *input)
{
	int		i;
	char	quote;

	i = 0;
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '\"')
		{
			quote = input[i];
			i++;
			while (input[i] && input[i] != quote)
				i++;
			if (!input[i])
			{
				ft_putstr_fd("minishell: ", 2);
				ft_putstr_fd("unexpected EOF while looking for matching `", 2);
				ft_putchar_fd(quote, 2);
				ft_putstr_fd("'\n", 2);
				data->exit_status = 2;
				return (0);
			}
		}
		i++;
	}
	return (1);
}

static
int
	__isinvalid(t_data *d, char *str)
{
	(void)d;
	if (!str || !(*str))
		return (1);
	if (!__quote_is_valid(d, str))
	{
		add_history(str);
		return (1);
	}
	return (0);
}

void
	parse_and_execute(t_data *data)
{
	if (!__isinvalid(data, data->user_input))
	{
		ms_split(&data->token, data->user_input);
		expand_token(data, &data->token);
		cmd_table_init(&data->cmd, &data->token);
		handle_heredoc(data, &data->cmd);
		check_token(&data->token, data);
		__save_std(data);
		init_pipe(data, &data->cmd);
		execute(data);
		restore_std(data);
		close_std(data);
		free_pipe(data);
		free_tokens(&data->token);
		delete_heredoc_file(&data->cmd);
		free_cmd(&data->cmd);
	}
}
