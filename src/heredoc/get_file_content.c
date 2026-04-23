/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_file_content.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 10:20:42 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/14 13:08:09 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__stop_prompt(char *input, char *uinput, char *sep)
{
	if (!ft_strcmp(input, "> ^C"))
	{
		free(uinput);
		set_global_bool(true);
	}
	else if (!ft_strcmp(input, sep))
		set_global_string(uinput);
	return (!ft_strcmp(input, "> ^C") || !ft_strcmp(input, sep));
}

static
int
	__should_expand(char *sep)
{
	int	i;

	i = 0;
	while (sep[i])
	{
		if (sep[i] == '\'' || sep[i] == '\"')
			return (0);
		i++;
	}
	return (1);
}

void
	get_file_content(t_data *d, t_cmd *cmd, char *sep, char *uinput)
{
	char	*input;
	char	*sep_no_quotes;

	sep_no_quotes = remove_quotes(sep);
	init_second_prompt_signal();
	input = readline("> ");
	if (input)
	{
		if (!__stop_prompt(input, uinput, sep_no_quotes))
		{
			input = realloc_and_join(input, "\n");
			uinput = realloc_and_join(uinput, input);
			if (__should_expand(sep))
				uinput = expand_heredoc(d, uinput);
			get_file_content(d, cmd, sep, uinput);
		}
		free(input);
	}
	else
	{
		xprint(2, "minishell: warning: here-document delimited by end-of-file "
			"(wanted `%s')\n", (void *[]){sep_no_quotes});
		set_global_string(uinput);
	}
	free(sep_no_quotes);
}
