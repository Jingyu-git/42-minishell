/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/09 23:50:00 by qijin             #+#    #+#             */
/*   Updated: 2026/06/13 16:44:47 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static char	*read_check_line(t_data *data)
{
	char	*line;

	setup_interactive_signals();
	line = readline("minishell$ ");
	if (g_signal == SIGINT)
	{
		data->exit_status = 130;
		g_signal = 0;
		if (!line)
			return (ft_strdup(""));
	}
	if (!line)
	{
		write(1, "exit\n", 5);
		return (NULL);
	}
	if (*line)
		add_history(line);
	return (line);
}

static t_token	*lexer_check_syntax(char *line, t_data *data)
{
	t_token	*tokens;

	tokens = lexer(line);
	free(line);
	if (!tokens)
		return (NULL);
	if (check_syntax(tokens))
	{
		free_tokens(tokens);
		data->exit_status = 2;
		return (NULL);
	}
	return (tokens);
}

static int	prepare_execution(t_data *data)
{
	t_cmd	*cmd;
	t_redir	*redir;

	cmd = data->cmd_list;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == T_HEREDOC)
			{
				if (!handle_heredoc(redir, data))
					return (0);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	expand_cmd(data);
	return (1);
}

static int	process_line(t_data *data)
{
	char		*line;
	t_token		*tokens;

	line = read_check_line(data);
	if (!line)
		return (0);
	tokens = lexer_check_syntax(line, data);
	if (!tokens)
		return (1);
	data->cmd_list = parser(tokens);
	free_tokens(tokens);
	if (!data->cmd_list)
		return (1);
	if (!prepare_execution(data))
	{
		free_cmds(data->cmd_list);
		data->cmd_list = NULL;
		if (data->exit_status != 130)
			data->exit_status = 1;
		return (1);
	}
	data->exit_status = executor(data);
	free_cmds(data->cmd_list);
	data->cmd_list = NULL;
	return (1);
}

int	main(int argc, char **argv, char **envp)
{
	t_data		data;

	(void)argc;
	(void)argv;
	data.env_list = init_env(envp);
	update_shlvl(&data.env_list);
	data.exit_status = 0;
	while (process_line(&data))
		;
	free_env(data.env_list);
	return (data.exit_status);
}
