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

static void	sort_envs(t_env **env_array, int count)
{
	t_env	*temp;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (i < count)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (ft_strncmp(env_array[j]->key, env_array[j + 1]->key,
					ft_strlen(env_array[j]->key)) > 0)
			{
				temp = env_array[j];
				env_array[j] = env_array[j + 1];
				env_array[j + 1] = temp;
			}
			j++;
		}
		i++;
	}
}

static int	count_envs(t_list *env)
{
	int	count;

	count = 0;
	while (env)
	{
		count++;
		env = env->next;
	}
	return (count);
}

static t_env	**env_array(t_list *env, int count)
{
	t_env	**env_array;
	int		i;

	env_array = (t_env **)malloc(sizeof(t_env *) * count);
	i = 0;
	if (!env_array)
		return (NULL);
	while (env)
	{
		env_array[i++] = (t_env *)env->content;
		env = env->next;
	}
	return (env_array);
}

static void	print_sorted_envs(t_env **env_array, int count)
{
	t_env	*env_s;
	int		i;

	i = 0;
	while (i < count)
	{
		env_s = env_array[i];
		if (env_s->key && env_s->value)
			ft_printf("declare -x %s=\"%s\"\n", env_s->key, env_s->value);
		else if (env_s->key)
			ft_printf("declare -x %s\n", env_s->key);
		i++;
	}
}

void	print_export_envs(t_minishell *ms)
{
	int		count;
	t_env	**arr;

	count = count_envs(ms->env);
	arr = env_array(ms->env, count);
	if (arr == NULL)
		return ;
	sort_envs(arr, count);
	print_sorted_envs(arr, count);
	free(arr);
}
