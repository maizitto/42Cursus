/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroyer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:11:48 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 21:20:56 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	destroy_env(void *content)
{
	t_env	*env;

	env = (t_env *)content;
	free(env->key);
	free(env->value);
	free(env);
}

void	destroy_envs(t_minishell *ms)
{
	t_list	*lst;

	lst = ms->env;
	if (lst != NULL)
		ft_lstclear(&lst, &destroy_env);
	ms->env = NULL;
}

void	destroy_minishell(t_minishell *ms)
{
	if (ms->ebt)
		clean_ebt(ms->ebt);
	ms->ebt = NULL;
	destroy_history(ms);
	destroy_envs(ms);
	rl_clear_history();
	return ;
}
