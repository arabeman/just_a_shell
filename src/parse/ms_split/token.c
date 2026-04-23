/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 11:30:03 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 14:59:33 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

t_token
	*new_token(char *str, t_type type)
{
	t_token	*new;

	new = ft_calloc(1, sizeof(t_token));
	if (new)
	{
		new->text = str;
		new->type = type;
	}
	return (new);
}

void
	add_token(t_token **tokens, char *text, t_type type)
{
	t_token	*newtkn;
	t_token	*tmp;

	newtkn = new_token(text, type);
	if (newtkn && tokens)
	{
		if (*tokens == NULL)
			*tokens = newtkn;
		else
		{
			tmp = *tokens;
			while (tmp->next)
				tmp = tmp->next;
			tmp->next = newtkn;
			newtkn->prev = tmp;
		}
	}
}

void
	free_tokens(t_token **words)
{
	t_token	*tmp;
	t_token	*tmp2;

	tmp = *words;
	while (tmp)
	{
		tmp2 = tmp->next;
		free(tmp->text);
		free(tmp);
		tmp = tmp2;
	}
	*words = NULL;
}
