/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/11 15:37:04 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	handle_output_redir(t_minishell *ms, t_redir *redir, char *h_input)
{
	int	flags;
	int	fd;

	flags = O_WRONLY | O_CREAT;
	if (redir->to == RT_APPEND)
		flags |= O_APPEND;
	fd = open_redir_file(ms, redir->filename, flags);
	if (fd < 0)
	{
		free(h_input);
		return (0);
	}
	write(fd, h_input, ft_strlen(h_input));
	close(fd);
	return (1);
}

static int	handle_stdin_redir(char *h_input)
{
	int	pipefd[2];

	pipe(pipefd);
	write(pipefd[1], h_input, ft_strlen(h_input));
	close(pipefd[1]);
	dup2(pipefd[0], STDIN_FILENO);
	close(pipefd[0]);
	return (1);
}

int	heredoc_redir(t_minishell *ms, t_list *r_node, char *h_input)
{
	t_redir	*redir;

	while (r_node)
	{
		redir = (t_redir *)r_node->content;
		if (redir->to == RT_WRITE || redir->to == RT_APPEND)
		{
			if (!handle_output_redir(ms, redir, h_input))
				return (0);
		}
		else if (redir->to == RT_STDIN)
		{
			if (!handle_stdin_redir(h_input))
				return (0);
		}
		r_node = r_node->next;
	}
	return (1);
}
