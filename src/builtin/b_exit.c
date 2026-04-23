/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 15:51:18 by nrabarij          #+#    #+#             */
/*   Updated: 2024/11/07 08:19:25 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include <limits.h>

static
int
	__chk_arg_overflow_underflow(const char *arg)
{
	int	sign;

	sign = 1;
	while (ft_isspace(*arg))
		arg++;
	if (*arg == '-' || *arg == '+')
	{
		if (*arg == '-')
			sign = -1;
		arg++;
	}
	while (*arg == '0')
		arg++;
	if (ft_strslen(arg, " ") > 19)
		return (1);
	if (ft_strslen(arg, " ") == 19)
	{
		if (sign == 1 && ft_strncmp(arg, "9223372036854775807", 19) > 0)
			return (1);
		if (sign == -1 && ft_strncmp(arg, "9223372036854775808", 19) > 0)
			return (1);
	}
	return (0);
}

static
int
	__is_numeric_argument(char *arg)
{
	int	i;

	if (!arg)
		return (0);
	i = 0;
	while (ft_isspace(arg[i]))
		i++;
	if (arg[i] == '-' || arg[i] == '+')
		i++;
	if (!arg[i])
		return (0);
	while (ft_isdigit(arg[i]))
		i++;
	while (ft_isspace(arg[i]))
		i++;
	if (arg[i])
		return (0);
	if (__chk_arg_overflow_underflow(arg))
		return (0);
	return (1);
}

static
void
	__print_exit_error(int code, char *arg)
{
	ft_putstr_fd("minishell: exit: ", 2);
	if (code == exit_nan && arg)
		xprint(2, "%s: numeric argument required\n", (void *[]){arg});
	else if (code == exit_arg)
		ft_putstr_fd("too many arguments\n", 2);
}

static
void
	__free_main_data_and_exit(int code, char *arg)
{
	t_data	*data;

	ft_putstr_fd("exit\n", 1);
	if (code == exit_nan || code == exit_arg)
		__print_exit_error(code, arg);
	data = get_global_data();
	free(data->user_input);
	data->user_input = NULL;
	if (code == exit_arg)
		return ;
	free_minishell(data);
	exit(code);
}

int
	b_exit(char **args)
{
	if (!args || !*args || ft_strncmp(*args, "exit", 5))
		return (1);
	if (ft_tablen(args) >= 2)
	{
		if (!__is_numeric_argument(args[1]))
		{
			__free_main_data_and_exit(exit_nan, args[1]);
			return (1);
		}
		if (ft_tablen(args) > 2)
		{
			__free_main_data_and_exit(exit_arg, NULL);
			return (1);
		}
		__free_main_data_and_exit(ft_atoi(args[1]), NULL);
		return (0);
	}
	__free_main_data_and_exit(EXIT_SUCCESS, NULL);
	return (0);
}
