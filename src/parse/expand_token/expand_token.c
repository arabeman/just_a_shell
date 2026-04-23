/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_token.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/30 15:15:11 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/07 08:21:20 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

static
void
	__get_tokenization_value(int c, int *re_tokenize)
{
	if (!re_tokenize)
		return ;
	if (c == '$')
		*re_tokenize = 1;
}

static
void
	__check_tokenization_value(int val, t_token **tokens, t_token *tkn)
{
	if (val)
		split_token(tokens, tkn);
}

static
void
	__init_loop(char **str, t_token **tmp, int *i, t_token *token)
{
	if (!str || !tmp || !i || !token)
		return ;
	*i = 0;
	*tmp = token->next;
	*str = token->text;
}

static
int
	__should_expand(char *str, int i, t_token *token)
{
	return ((str[i] == '$' || str[i] == '\'' || str[i] == '\"')
		&& (!token->prev || token->prev->type != HEREDOC)
		&& !(string_is_empty(str)));
}

void
	expand_token(t_data *data, t_token **tokens)
{
	t_token	*tmp;
	t_token	*token;
	char	*str;
	int		i;
	int		re_tokenize;

	re_tokenize = 0;
	token = *tokens;
	while (token)
	{
		__init_loop(&str, &tmp, &i, token);
		while (str[i])
		{
			if (__should_expand(str, i, token))
			{
				__get_tokenization_value(str[i], &re_tokenize);
				token->text = expanded_token(data, str);
				__check_tokenization_value(re_tokenize, tokens, token);
				break ;
			}
			i++;
		}
		token = tmp;
	}
}
