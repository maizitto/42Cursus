/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/11 15:37:22 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	eof_heredoc(char *line, char *heredoc_word)
{
	size_t	line_len;

	line_len = ft_strlen(line);
	if (line[line_len - 1] == '\n')
		line[line_len - 1] = '\0';
	return (ft_strncmp(line, heredoc_word, line_len) == 0);
}

static int	init_pipe(int *pipe_fd)
{
	if (pipe(pipe_fd) < 0)
	{
		ft_putstr_fd("Error creating pipe\n", STDERR_FILENO);
		return (0);
	}
	return (1);
}

char	*heredoc(t_command *command)
{
	int		pipe_fd[2];
	char	*line;
	char	*heredoc_input;

	if (init_pipe(pipe_fd) == 0)
		return (NULL);
	while (true)
	{
		ft_putstr_fd("> ", STDOUT_FILENO);
		line = get_next_line(STDIN_FILENO);
		if (!line)
			break ;
		if (eof_heredoc(line, command->heredoc_word))
		{
			free(line);
			break ;
		}
		write(pipe_fd[1], line, ft_strlen(line));
		write(pipe_fd[1], "\n", 1);
		free(line);
	}
	close(pipe_fd[1]);
	heredoc_input = file_to_str(pipe_fd[0]);
	close(pipe_fd[0]);
	return (heredoc_input);
}

int	heredoc_command(t_minishell *ms, t_command *command)
{
	char	*heredoc_input;
	bool	already_printed;

	already_printed = false;
	heredoc_input = heredoc(command);
	if (!heredoc_input)
	{
		ms->last_exit_status = 1;
		return (0);
	}
	if (command->redirections)
	{
		if (heredoc_redir(ms, command->redirections,
				heredoc_input) == 0)
			return (0);
		free(heredoc_input);
		heredoc_input = NULL;
	}
	else if (!already_printed)
	{
		ft_putstr_fd(heredoc_input, STDOUT_FILENO);
		already_printed = true;
		free(heredoc_input);
	}
	return (1);
}
