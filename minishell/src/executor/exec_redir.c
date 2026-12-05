/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:30:51 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	save_redir(t_minishell *ms)
{
	ms->saved_stdin = dup(STDIN_FILENO);
	ms->saved_stdout = dup(STDOUT_FILENO);
	ms->saved_stderr = dup(STDERR_FILENO);
}

void	restore_redir(t_minishell *ms)
{
	dup2(ms->saved_stdin, STDIN_FILENO);
	dup2(ms->saved_stdout, STDOUT_FILENO);
	dup2(ms->saved_stderr, STDERR_FILENO);
	close(ms->saved_stdin);
	close(ms->saved_stdout);
	close(ms->saved_stderr);
}

static int	write_read_redir(t_minishell *ms, t_redir *redir)
{
	int	flags;
	int	fd;

	if (redir->from == RT_STDIN)
		flags = O_RDONLY;
	else
	{
		flags = O_WRONLY | O_CREAT;
		if (redir->to == RT_APPEND)
			flags |= O_APPEND;
		else
			flags |= O_TRUNC;
	}
	fd = open_redir_file(ms, redir->filename, flags);
	if (fd < 0)
		return (0);
	if (redir->from == RT_STDIN)
		dup2(fd, STDIN_FILENO);
	else if (redir->from == RT_STDOUT)
		dup2(fd, STDOUT_FILENO);
	else if (redir->from == RT_STDERR)
		dup2(fd, STDERR_FILENO);
	close(fd);
	return (1);
}

int	handle_redir(t_minishell *ms, t_command *command)
{
	t_list	*redir_node;
	t_redir	*redir;

	if (command->heredoc && heredoc_command(ms, command) == 0)
		return (0);
	else
	{
		redir_node = command->redirections;
		while (redir_node)
		{
			redir = (t_redir *)redir_node->content;
			if (redir->to == RT_WRITE || redir->to == RT_APPEND)
			{
				if (write_read_redir(ms, redir) == 0)
					return (0);
			}
			else if (redir->to == RT_READ)
			{
				if (write_read_redir(ms, redir) == 0)
					return (0);
			}
			redir_node = redir_node->next;
		}
	}
	return (1);
}

int	open_redir_file(t_minishell *ms, char *filename, int flags)
{
	int	fd;

	fd = open(filename, flags, 0644);
	if (fd < 0)
	{
		if (check_file_permissions(filename, W_OK) == PERMISSION_ERROR)
			ft_putstr_fd(" Permission denied\n", STDERR_FILENO);
		else if (check_file_permissions(filename, W_OK) == FILE_NOT_FOUND_ERROR)
			ft_putstr_fd(" No such file or directory\n", STDERR_FILENO);
		else
			ft_putstr_fd("Error opening file\n", STDERR_FILENO);
		ms->last_exit_status = 1;
		return (-1);
	}
	return (fd);
}
