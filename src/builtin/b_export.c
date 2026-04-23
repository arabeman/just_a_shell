/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 13:33:57 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/02 13:32:12 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static int	__key_is_valid(char *key)
{
	int	is_valid;
	int	i;

	is_valid = 1;
	i = 0;
	if (!ft_isalpha(key[0]) && key[0] != '_')
		is_valid = 0;
	while (key[i])
	{
		if (!ft_isalpha(key[i]) && !ft_isalnum(key[i]) && key[i] != '_')
			is_valid = 0;
		i++;
	}
	if (!is_valid)
	{
		xprint(2, "minishell: export: `%s': not a valid identifier\n",
			(void *[]){key});
		free(key);
	}
	return (is_valid);
}

static void	__update_path(char *str)
{
	t_data	*data;

	data = get_global_data();
	ft_free_tab(data->path);
	data->path = ft_split(str, ':');
}

static int	__handle_export(t_data *data, char *str)
{
	int		chk[2];
	char	*key;
	char	tmp[4096];

	ft_bzero(chk, sizeof(int) * 2);
	ft_bzero(tmp, 4096);
	while (str && str[chk[1]] && str[chk[1]] != '=')
		(chk[1])++;
	key = ft_substr(str, 0, chk[1]);
	if (key)
		chk[0] = __key_is_valid(key);
	if (chk[0])
	{
		if (str[chk[1]] == '=')
		{
			(void)ft_strcpy(tmp, str + chk[1] + 1);
			if (!ft_strcmp(key, "PATH"))
				__update_path(tmp);
			ft_setenv(&data->env, key, tmp, data);
		}
		else if (str[chk[1]] != '=' && !ft_getenv(&data->env, key))
			ft_setenv(&data->env, key, NULL, data);
		free(key);
	}
	return (!chk[0]);
}

static void	__display_export(t_data *data)
{
	int		i;
	char	**key;

	i = 0;
	key = char_array_env_key(data->env);
	while (key[i])
	{
		xprint(1, "export %s", (void *[]){key[i]});
		if (ft_getenv(&data->env, key[i]))
			xprint(1, "=\"%s\"", (void *[]){ft_getenv(&data->env, key[i])});
		ft_putchar_fd('\n', 1);
		i++;
	}
	ft_free_tab(key);
}

int	b_export(char **args)
{
	int		exit_status;
	t_data	*data;

	exit_status = 0;
	data = get_global_data();
	if (!args || !*args)
		return (0);
	if (args && !args[1])
		return (__display_export(data), 0);
	args = args + 1;
	while (*args)
	{
		exit_status = __handle_export(data, *args);
		args++;
	}
	return (exit_status);
}
