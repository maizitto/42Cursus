/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env_aux.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:58:25 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/21 10:26:28 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	clean_env_node(t_env *env)
{
	free(env->key);
	free(env->value);
	free(env);
}

static void	append_e_node(t_list **env_list, char *key, char *value)
{
	t_env	*env;
	t_list	*node;

	env = (t_env *)malloc(sizeof(t_env));
	if (!env)
		return ;
	env->key = ft_strdup(key);
	if (value)
		env->value = ft_strdup(value);
	else
		env->value = NULL;
	if (!env->key || (value && !env->value))
	{
		clean_env_node(env);
		return ;
	}
	node = ft_lstnew(env);
	if (!node)
	{
		clean_env_node(env);
		return ;
	}
	ft_lstadd_back(env_list, node);
}

int	ms_set_env(t_minishell *ms, char *key, char *value)
{
	t_list	*node;
	t_env	*env;

	node = ms->env;
	while (node)
	{
		env = (t_env *)node->content;
		if (ft_strncmp(env->key, key, ft_strlen(env->key)) == 0)
		{
			free(env->value);
			if (value == NULL)
				env->value = NULL;
			else
				env->value = ft_strdup(value);
			if (!env->value)
				return (1);
			return (0);
		}
		node = node->next;
	}
	append_e_node(&ms->env, key, value);
	return (0);
}

int	ms_append_env(t_minishell *ms, char *key, char *value)
{
	t_list	*node;
	t_env	*env;
	char	*new_value;

	node = ms->env;
	while (node)
	{
		env = (t_env *)node->content;
		if (ft_strncmp(env->key, key, ft_strlen(env->key)) == 0)
		{
			new_value = ft_strjoin(env->value, value);
			if (!new_value)
				return (1);
			free(env->value);
			env->value = new_value;
			return (0);
		}
		node = node->next;
	}
	append_e_node(&ms->env, key, value);
	return (0);
}

char	*ms_get_env(t_minishell *ms, char *key)
{
	t_list	*node;
	t_env	*env;

	node = ms->env;
	while (node)
	{
		env = (t_env *)node->content;
		if (ft_strncmp(env->key, key, ft_strlen(env->key)) == 0)
			return (ft_strdup(env->value));
		node = node->next;
	}
	return (NULL);
}
