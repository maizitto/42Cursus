/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_minis.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 10:45:23 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/21 11:05:25 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	reset_ms(t_minishell *ms)
{
	if (ms->ebt)
		clean_ebt(ms->ebt);
	ms->ebt = NULL;
	return ;
}

t_list	*extract_from_env(char **env)
{
	t_list	*env_list;

	env_list = NULL;
	add_env_node(&env_list, "SHLVL", env);
	add_env_node(&env_list, "PWD", env);
	add_env_node(&env_list, "OLDPWD", env);
	add_env_node(&env_list, "HOME", env);
	add_env_node(&env_list, "USER", env);
	add_env_node(&env_list, "TERM", env);
	add_env_node(&env_list, "PATH", env);
	add_env_node(&env_list, "XDG_CACHE_HOME", env);
	add_env_node(&env_list, "XDG_CONFIG_HOME", env);
	add_env_node(&env_list, "XDG_DATA_HOME", env);
	add_env_node(&env_list, "XDG_RUNTIME_DIR", env);
	add_env_node(&env_list, "DISPLAY", env);
	add_env_node(&env_list, "_", env);
	return (env_list);
}

void	init_minis(t_minishell *ms, char **envp)
{
	ms->ebt = NULL;
	ms->env = extract_from_env(envp);
	ms->pid = getpid();
	ms->pids = NULL;
	ms->history.old_cmds = NULL;
	ms->history.idx = 0;
	ms->last_exit_status = 0;
	ms->saved_stdin = 0;
	ms->saved_stdout = 0;
	ms->saved_stderr = 0;
	ms->exit_ms = -1;
}
