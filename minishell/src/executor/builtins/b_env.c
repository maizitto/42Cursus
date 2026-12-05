/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 12:06:25 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

void	b_env(t_minishell *ms, char **args)
{
	t_list	*env;
	t_env	*env_s;

	(void)args;
	env = ms->env;
	if (env == NULL)
	{
		ft_printf("env is empty\n");
		return ;
	}
	while (env)
	{
		env_s = (t_env *)env->content;
		if (env_s != NULL && env_s->key != NULL && env_s->value != NULL)
			ft_printf("%s=%s\n", env_s->key, env_s->value);
		env = env->next;
	}
}

static void	ms_remove_env(t_minishell *ms, char *key)
{
	t_list	*node;
	t_list	*prev;
	t_env	*env;

	node = ms->env;
	prev = NULL;
	while (node)
	{
		env = (t_env *)node->content;
		if (ft_strncmp(env->key, key, ft_strlen(env->key)) == 0)
		{
			if (prev == NULL)
				ms->env = node->next;
			else
				prev->next = node->next;
			free(env->key);
			free(env->value);
			free(env);
			free(node);
			return ;
		}
		prev = node;
		node = node->next;
	}
}

void	b_unset(t_minishell *ms, char **args)
{
	int	i;

	i = 0;
	while (args && args[i])
	{
		ms_remove_env(ms, args[i]);
		i++;
	}
}
