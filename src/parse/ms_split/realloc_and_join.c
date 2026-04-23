/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   realloc_and_join.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 11:58:15 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 11:43:26 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

char
	*realloc_and_join(char *str1, char *str2)
{
	char	*tmp;

	tmp = ft_strjoin(str1, str2);
	free(str1);
	return (tmp);
}
