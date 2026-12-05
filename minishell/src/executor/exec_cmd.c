/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 21:07:10 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	**get_envs(t_list *envs, int i)
{
	char	**env;
	t_list	*node;
	t_env	*env_node;

	node = envs;
	while (node)
	{
		i++;
		node = node->next;
	}
	env = malloc(sizeof(char *) * (i + 1));
	if (!env)
		return (NULL);
	i = 0;
	node = envs;
	while (node)
	{
		env_node = (t_env *)node->content;
		env[i] = ft_strjoin(env_node->key, "=");
		env[i] = ft_strjoin(env[i], env_node->value);
		node = node->next;
		i++;
	}
	env[i] = NULL;
	return (env);
}

static void	exec_cmd(t_minishell *ms, t_command *command, t_list *envs)
{
	char	*cmd_path;
	char	**envs_arr;
	int		exit_code;

	if (!command)
		exit(1);
	if (handle_redir(ms, command) == 0)
		exit(1);
	if (!command->command)
		exit(0);
	cmd_path = get_path_for_exec(ms, command->command, &exit_code);
	if (!cmd_path)
		exit(exit_code);
	envs_arr = get_envs(envs, 0);
	add_str_head(&command->args, cmd_path);
	execve(cmd_path, command->args, envs_arr);
	clean_matrix((void **)envs_arr);
	if (envs)
		ft_lstclear(&envs, &destroy_env);
	free_cmd(command);
	destroy_minishell(ms);
	exit(-1);
}

static void	exec_parent(t_minishell *ms, pid_t child_pid)
{
	int	status;

	if (waitpid(child_pid, &status, 0) < 0)
	{
		if (get_g_signal() == SIGINT)
			return ;
		ft_putstr_fd("Error waiting for child process\n", STDERR_FILENO);
		return ;
	}
	if (WIFSIGNALED(status))
	{
		set_g_signal(WTERMSIG(status));
		if (WTERMSIG(status) != SIGINT)
			ft_printf("%s\n", strsignal(WTERMSIG(status)));
	}
	if (WIFEXITED(status))
		ms->last_exit_status = WEXITSTATUS(status);
}

static int	exec_cmd_fork(t_minishell *ms, t_command *command)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		ft_putstr_fd("Error forking process\n", STDERR_FILENO);
		return (0);
	}
	if (pid == 0)
		exec_cmd(ms, command, ms->env);
	else
		exec_parent(ms, pid);
	return (1);
}

int	fork_and_exec(t_minishell *ms, t_command *command)
{
	int		result;

	if (!command)
		return (0);
	save_redir(ms);
	command->args = expand_wildcard(command->args);
	if (is_builtin(command->command))
	{
		b_exec(ms, command);
		restore_redir(ms);
		if (ms->last_exit_status == 0)
			return (1);
		else
			return (0);
	}
	else
	{
		result = exec_cmd_fork(ms, command);
		restore_redir(ms);
		return (result);
	}
}
