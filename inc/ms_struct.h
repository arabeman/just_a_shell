/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_struct.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/24 11:20:05 by nrabarij          #+#    #+#             */
/*   Updated: 2024/11/01 12:58:08 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_STRUCT_H
# define MS_STRUCT_H

typedef struct s_redir
{
	char					*name;
	t_type					type;
	struct s_redir			*next;
}							t_redir;

typedef struct s_cmd
{
	int						id;
	pid_t					pid;
	char					**args;
	t_redir					*redir;
	struct s_cmd			*next;
	struct s_cmd			*prev;
}							t_cmd;

typedef struct s_env
{
	char					*env;
	char					*key;
	char					*value;
	struct s_env			*next;
}							t_env;

typedef struct s_token
{
	char					*text;
	t_type					type;
	struct s_token			*next;
	struct s_token			*prev;
}							t_token;

typedef struct s_msh
{
	char				*user_input;
	t_env				*env;
	char				**path;
	char				*user;
	char				*cwd;
	t_token				*token;
	t_cmd				*cmd;
	int					**pipes;
	int					exit_status;
	int					std_in;
	int					std_out;
}					t_data;

#endif
