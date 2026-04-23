/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 11:53:38 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 15:16:27 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__is_special_case(char **arg)
{
	char	*home;
	char	*join;

	if (!arg || !*arg)
		return (0);
	if (!ft_strcmp(*arg, "-") || !ft_strcmp(*arg, "--")
		|| !ft_strcmp(*arg, "~"))
		return (1);
	if ((*arg)[0] == '~' && (*arg)[1] == '/')
	{
		home = ft_getenv(&get_global_data()->env, "HOME");
		join = ft_strjoin(home, &(*arg)[1]);
		free(*arg);
		*arg = join;
	}
	return (0);
}

static
int
	__update_data_env(void)
{
	t_data	*data;
	char	*directory;

	data = get_global_data();
	if (!ft_getenv(&data->env, "PWD"))
	{
		directory = getcwd(NULL, 0);
		ft_setenv(&data->env, "PWD", directory, data);
		free(directory);
	}
	ft_setenv(&data->env, "OLDPWD", ft_getenv(&data->env, "PWD"), data);
	directory = getcwd(NULL, 0);
	ft_setenv(&data->env, "PWD", directory, data);
	free(directory);
	return (0);
}

static
int
	__update_args_for_cd_special_cases(char **args, const char *key)
{
	free(args[1]);
	errno = 0;
	args[1] = ft_strdup(ft_getenv(&get_global_data()->env, key));
	return (xperror(NULL), errno);
}

static
int
	__cd_special_cases(char **args)
{
	t_data	*data;

	data = get_global_data();
	if (!ft_strcmp(args[1], "-"))
	{
		if (ft_getenv(&data->env, "OLDPWD"))
			return (__update_args_for_cd_special_cases(args, "OLDPWD"));
		else
			return (xperror("cd: OLDPWD not set"), 1);
	}
	else if (!ft_strcmp(args[1], "--") || !ft_strcmp(args[1], "~"))
	{
		if (ft_getenv(&data->env, "HOME"))
			return (__update_args_for_cd_special_cases(args, "HOME"));
		else
			return (xperror("cd: HOME not set"), 1);
	}
	return (0);
}

int
	b_cd(char **args)
{
	int	with_pwd;

	with_pwd = 0;
	if (!args || !*args || ft_strncmp(*args, "cd", 3))
		return (1);
	if (ft_tablen(args) > 2)
		return (xperror("cd: too many arguments"), 1);
	if (args[1] == NULL)
	{
		if (chdir(getenv("HOME")))
			return (xperror(NULL), 1);
	}
	else
	{
		(void)(!ft_strcmp(args[1], "-") && ++with_pwd);
		if (__is_special_case(&(args[1])))
			(void)(__cd_special_cases(args) && with_pwd--);
		if (chdir(args[1]))
			return (xperror(NULL), 1);
	}
	__update_data_env();
	if (with_pwd > 0)
		b_pwd((char *[]){"pwd", NULL});
	return (0);
}
