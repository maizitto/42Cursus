/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static void	append_env_node_ex(t_list **env_list, char *key, char *value)
{
	t_env	*env;
	t_list	*node;

	env = (t_env *)malloc(sizeof(t_env));
	env->key = ft_strdup(key);
	if (!env->key)
		free(env);
	if (value == NULL)
		env->value = NULL;
	else
		env->value = ft_strdup(value);
	node = ft_lstnew(env);
	if (!node)
	{
		free(env->key);
		free(env->value);
		free(env);
	}
	ft_lstadd_back(env_list, node);
}

static int	ms_append_env(t_minishell *ms, char *key, char *value)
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
	append_env_node_ex(&ms->env, key, value);
	return (0);
}

static void	split_export(t_minishell *ms, char *arg)
{
	char	**temp;

	if (!arg)
		return ;
	if (ft_strchr(arg, '+') && *(ft_strchr(arg, '+') + 1) == '=')
	{
		temp = ft_split(arg, '+');
		if (temp && temp[0] && temp[1])
			ms_append_env(ms, temp[0], temp[1] + 1);
		clean_matrix((void **)temp);
	}
	else if (ft_strchr(arg, '='))
	{
		temp = ft_split(arg, '=');
		if (temp && temp[0] && temp[1])
			ms_set_env(ms, temp[0], temp[1]);
		else if (temp && temp[0])
			ms_set_env(ms, temp[0], "");
		clean_matrix((void **)temp);
	}
	else
		ms_set_env(ms, arg, NULL);
}

void	b_export(t_minishell *ms, char **args)
{
	int		i;
	char	*hyphen_pos;
	char	*equal_pos;

	if (!args || !args[0])
	{
		print_export_envs(ms);
		return ;
	}
	i = 0;
	while (args[i])
	{
		hyphen_pos = ft_strchr(args[i], '-');
		equal_pos = ft_strchr(args[i], '=');
		if ((hyphen_pos && equal_pos && hyphen_pos < equal_pos) || (hyphen_pos
				&& !equal_pos) || !ft_isalpha(args[i][0]) || args[0][0] == '=')
		{
			ft_putstr_fd(" not a valid identifier\n", STDERR_FILENO);
			ms->last_exit_status = 1;
			return ;
		}
		split_export(ms, args[i]);
		i++;
	}
}
