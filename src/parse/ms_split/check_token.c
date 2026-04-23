/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/05 08:08:21 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/04 15:49:14 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

int
	token_error_message(char *str)
{
	t_data	*data;

	data = get_global_data();
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd("syntax error near unexpected token `", 2);
	ft_putstr_fd(str, 2);
	ft_putstr_fd("'\n", 2);
	delete_heredoc_file(&data->cmd);
	data->exit_status = 2;
	return (0);
}

static
int
	__unexpected_token(t_token **tokens)
{
	t_token	*token;

	token = *tokens;
	while (token)
	{
		if (token->type == PIPE && (!token->prev || (token->next
					&& token->next->type == PIPE)))
			return (token_error_message(token->text));
		else if (token->type != PIPE && token->type != TEXT && token->next
			&& token->next->type != TEXT)
			return (token_error_message(token->next->text));
		else if (token->type != PIPE && token->type != TEXT && !token->next)
			return (token_error_message("newline"));
		if (token->type == PIPE && !token->next)
		{
			free_tokens(tokens);
			*tokens = NULL;
			return (2);
		}
		token = token->next;
	}
	return (1);
}

void
	check_token(t_token **tokens, t_data *data)
{
	int	token_is_valid;

	token_is_valid = 1;
	token_is_valid = __unexpected_token(tokens);
	if (!token_is_valid)
	{
		free_tokens(&data->token);
		data->token = NULL;
		free_cmd(&data->cmd);
		data->cmd = NULL;
		if (data->pipes)
			free_pipe(data);
		data->exit_status = 2;
	}
	if (token_is_valid == 2)
	{
		free_cmd(&data->cmd);
		if (data->pipes)
			free_pipe(data);
		second_prompt(data);
		if (data->token)
			free_tokens(&data->token);
		return ;
	}
	add_history(data->user_input);
}
