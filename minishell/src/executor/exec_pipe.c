/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	f_process(void)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		ft_putstr_fd("Error forking process\n", STDERR_FILENO);
		return (0);
	}
	return (pid);
}

static void	exec_child(t_minishell *ms, t_ebt *cmd, int *pipe_fd, int std_fd)
{
	close(pipe_fd[1 - std_fd]);
	dup2(pipe_fd[std_fd], std_fd);
	close(pipe_fd[std_fd]);
	execute(ms, cmd);
	exit(0);
}

static int	child_process(t_minishell *ms, t_ebt *cmd, int *pipe_fd, int std_fd)
{
	pid_t	pid;

	pid = f_process();
	if (pid == 0)
		exec_child(ms, cmd, pipe_fd, std_fd);
	else if (pid < 0)
		return (0);
	return (pid);
}

static int	close_pipe(int *pipe_fd, pid_t pid1, pid_t pid2)
{
	int	status1;
	int	status2;

	close(pipe_fd[0]);
	close(pipe_fd[1]);
	waitpid(pid1, &status1, 0);
	waitpid(pid2, &status2, 0);
	if (WIFEXITED(status1) && WIFEXITED(status2))
		if (WEXITSTATUS(status1) != 0 || WEXITSTATUS(status2) != 0)
			return (0);
	return (1);
}

int	exec_pipe(t_minishell *ms, t_ebt *left, t_ebt *right)
{
	int		pipe_fd[2];
	pid_t	pid1;
	pid_t	pid2;

	if (pipe(pipe_fd) < 0)
	{
		ft_putstr_fd("Error creating pipe\n", STDERR_FILENO);
		return (0);
	}
	pid1 = child_process(ms, left, pipe_fd, STDOUT_FILENO);
	if (pid1 == 0)
		return (0);
	pid2 = child_process(ms, right, pipe_fd, STDIN_FILENO);
	if (pid2 == 0)
		return (0);
	return (close_pipe(pipe_fd, pid1, pid2));
}
