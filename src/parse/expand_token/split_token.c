/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:58:40 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 11:47:30 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

static
int
	__add_text(t_token **tokens, char *str)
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
		if (!str[i] || ft_isspace(str[i]))
			break ;
		i++;
	}
	add_token(tokens, ft_substr(str, 0, i), TEXT);
	return (i);
}

static
void
	__update_token(t_token **tokens, t_token **splitted, t_token *to_split)
{
	t_token	*tmp;

	tmp = *splitted;
	if (!splitted)
		return ;
	tmp->prev = to_split->prev;
	if (to_split->prev)
		to_split->prev->next = tmp;
	else
		(*tokens) = tmp;
	while (tmp->next)
		tmp = tmp->next;
	if (to_split->next)
	{
		to_split->next->prev = tmp;
		tmp->next = to_split->next;
	}
}

static
void
	__expand_split(t_token **tokens, t_token *to_split, char *str)
{
	t_token	*splitted;
	int		i;

	i = 0;
	splitted = NULL;
	if (!str[i])
		add_token(&splitted, ft_strdup(""), TEXT);
	else
	{
		while (str[i])
		{
			while (str[i] && ft_isspace(str[i]))
				i++;
			if (str[i])
				i += __add_text(&splitted, str + i);
		}
	}
	__update_token(tokens, &splitted, to_split);
}

void
	split_token(t_token **tokens, t_token *to_split)
{
	t_token	*token;

	token = *tokens;
	while (token)
	{
		if (token == to_split)
		{
			__expand_split(tokens, to_split, token->text);
			token = to_split->next;
			free(to_split->text);
			free(to_split);
		}
		else
			token = token->next;
	}
}
