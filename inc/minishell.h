/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/18 19:06:33 by nrabarij          #+#    #+#             */
/*   Updated: 2024/11/04 15:57:49 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/libft.h"

# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stddef.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include "ms_const.h"
# include "ms_struct.h"
# include "ms_builtin.h"
# include <termios.h>
# ifndef LIBFT_H
#  include <stdlib.h>
#  include <unistd.h>
# endif

// assets

char	*get_global_string(void);
void	set_global_string(char *str);

void	free_minishell(t_data *d);
int		init_minishell(t_data *d, char **en);

// builtin

int		b_cd(char **args);
int		b_echo(char **args);
int		b_env(char **args);
int		b_exit(char **args);
int		b_export(char **args);
int		b_pwd(char **args);
int		b_unset(char **args);

void	exec_builtin(t_data *data, t_cmd *cmd, int **fd);

// command

void	cmd_table_init(t_cmd **cmd, t_token **tokens);
t_cmd	*new_cmd(int id);
void	add_cmd(t_cmd **cmd, int id);
t_cmd	*last_cmd(t_cmd **cmd);
void	free_cmd(t_cmd **cmd);
int		number_of_cmd(t_cmd **cmd);

t_redir	*new_redir(char *name, t_type type);
void	add_redir(t_redir **redir, char *name, t_type type);
void	free_redir(t_redir **redir);

// data

t_data	*get_global_data(void);
void	init_data(t_data *data, char **env);
void	free_data(t_data *data);

// env

char	**char_array_env(t_env *env);
char	**char_array_env_key(t_env *env);

t_env	*new_env(char *env, char *value);
void	free_env(t_env *env);
void	display_env(t_data *data);

char	*ft_getenv(t_env **env, const char *key);
void	ft_setenv(t_env **env, char *key, char *value, t_data *data);

t_env	**get_global_env_list(void);
void	set_global_env_list(t_env **env);

// execute

void	set_exit_status(int status, t_cmd *cmd);
int		is_path(char *str);
char	*access_exec(char **path, char *cmd, char **args);
void	exec_cmd(t_data *data, t_cmd *cmd, int **fd);
void	execute(t_data *data);

void	init_pipe(t_data *data, t_cmd **cmds);
void	close_pipe(int **fd);
void	free_pipe(t_data *data);
void	dup_pipe(t_cmd *cmd, int **fd);

void	restore_std(t_data *data);
void	close_std(t_data *data);

// heredoc

char	*expand_heredoc(t_data *data, char *str);
void	get_file_content(t_data *data, t_cmd *cmd, char *sep, char *uinput);
void	handle_heredoc(t_data *data, t_cmd **commands);
char	*hd_filename(t_cmd *cmd);
void	create_heredoc_file(t_cmd *cmd, char *str);
void	delete_heredoc_file(t_cmd **cmds);

char	*remove_quotes(char *delimiter);

// locale

int		ms_getshlvl(char **env);

// parse

void	expand_token(t_data *data, t_token **tokens);
int		expanded_length(t_data *data, char *str);
char	*expanded_token(t_data *data, char *str);
int		expanded_dollars(t_data *data, char *new_tkn, char *old_tkn, int i);
void	split_token(t_token **tokens, t_token *to_split);
int		valid_var_char(int c);

int		token_error_message(char *str);
void	check_token(t_token **tokens, t_data *data);
void	ms_split(t_token **tokens, char *user_input);
char	*realloc_and_join(char *str1, char *str2);
void	second_prompt(t_data *data);

t_token	*new_token(char *str, t_type type);
void	add_token(t_token **tokens, char *text, t_type type);
void	free_tokens(t_token **words);

void	parse_and_execute(t_data *data);

// redirection

void	dup_redir(t_cmd *cmd, t_redir **output, bool not_exec);

// signal

void	during_command_signal(int signal);
bool	is_minishell(char *exec);
void	init_signal_command(char *exec);

bool	get_global_bool(void);
void	set_global_bool(bool boolean);

void	init_heredoc_signal(void);
void	init_second_prompt_signal(void);

void	init_signal(void);
void	ignore_signal(void);

void	toggle_echoctl(int enable);
int		string_is_empty(char *str);

#endif
