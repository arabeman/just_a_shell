/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 17:47:42 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 15:32:27 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

static
int
	__sep_type(char c, char after_c)
{
	if (c && after_c)
	{
		if (c == '<' && after_c == '<')
			return (HEREDOC);
		if (c == '>' && after_c == '>')
			return (APPEND);
	}
	if (c)
	{
		if (c == '|')
			return (PIPE);
		if (c == '<')
			return (INPUT);
		if (c == '>')
			return (OUTPUT);
	}
	return (TEXT);
}

static
void
	__check_hd(t_token **tokens)
{
	t_token	*token;

	token = *tokens;
	while (token)
	{
		if (token->type == HEREDOC && token->next
			&& token->next->type != TEXT)
		{
			token_error_message(token->text);
			free_tokens(tokens);
			*tokens = NULL;
			return ;
		}
		token = token->next;
	}
}

static
int
	__add_text_token(t_token **tokens, char *str)
{
	int		i;
	char	quote;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
				i++;
			i++;
			continue ;
		}
		if (!str[i] || ft_isspace(str[i])
			|| __sep_type(str[i], str[i + 1]))
			break ;
		i++;
	}
	add_token(tokens, ft_substr(str, 0, i), TEXT);
	return (i);
}

static
int
	__add_separator_token(t_token **tokens, char *str)
{
	if (__sep_type(str[0], str[1]))
	{
		if (__sep_type(str[0], str[1]) >= 4 && __sep_type(str[0],
				str[1]) <= 5)
		{
			add_token(tokens, ft_substr(str, 0, 2), __sep_type(str[0],
					str[1]));
			return (2);
		}
		else
		{
			add_token(tokens, ft_substr(str, 0, 1), __sep_type(str[0],
					str[1]));
			return (1);
		}
	}
	return (1);
}

void
	ms_split(t_token **tokens, char *user_input)
{
	int	i;

	i = 0;
	*tokens = NULL;
	while (user_input[i])
	{
		while (user_input[i] && ft_isspace(user_input[i]))
			i++;
		if (user_input[i])
		{
			if (__sep_type(user_input[i], user_input[i + 1]))
				i += __add_separator_token(tokens, user_input + i);
			else
				i += __add_text_token(tokens, user_input + i);
		}
	}
	__check_hd(tokens);
}
