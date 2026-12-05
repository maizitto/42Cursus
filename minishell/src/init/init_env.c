/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:58:25 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/21 10:48:53 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_env(char *var, char **env)
{
	int		i;
	char	**split;
	char	*temp;
	char	*contents;

	i = 0;
	if (env == NULL)
		return (NULL);
	while (env[i])
	{
		split = ft_split(env[i++], '=');
		temp = split[0];
		if (ft_strncmp(temp, var, ft_strlen(temp)) == 0)
		{
			contents = ft_strdup(split[1]);
			clean_matrix((void **)split);
			return (contents);
		}
		clean_matrix((void **)split);
	}
	return (NULL);
}

static char	*init_env(char *key)
{
	int		i;
	t_env	map[13];

	map[0] = (t_env){.key = "SHLVL", .value = "1"};
	map[1] = (t_env){.key = "PWD", .value = "/"};
	map[2] = (t_env){.key = "OLDPWD", .value = "/"};
	map[3] = (t_env){.key = "HOME", .value = "/"};
	map[4] = (t_env){.key = "USER", .value = "default_user"};
	map[5] = (t_env){.key = "TERM", .value = "xterm-256color"};
	map[6] = (t_env){.key = "PATH",
		.value = "/usr/local/sbin:/usr/local/bin:/usr/bin:/bin"};
	map[7] = (t_env){.key = "_", .value = "minishell"};
	map[8] = (t_env){.key = "XDG_CACHE_HOME", .value = "~/.cache"};
	map[9] = (t_env){.key = "XDG_CONFIG_HOME", .value = "~/.config"};
	map[10] = (t_env){.key = "XDG_DATA_HOME",
		.value = "~/.local/share"};
	map[11] = (t_env){.key = "XDG_RUNTIME_DIR",
		.value = "/run/user/1000/"};
	map[12] = (t_env){.key = "DISPLAY", .value = ":0"};
	i = -1;
	while (map[++i].key)
		if (ft_strncmp(key, map[i].key,
				ft_strlen(map[i].key)) == 0)
			return (ft_strdup(map[i].value));
	return (ft_strdup(""));
}

static t_list	*create_node(char *key, char **env)
{
	t_env	*env_s;
	t_list	*node;
	char	*value;

	env_s = (t_env *)malloc(sizeof(t_env));
	if (!env_s)
		return (NULL);
	value = get_env(key, env);
	if (value == NULL)
		env_s->value = init_env(key);
	else if (value != NULL && ft_strncmp(key, "SHLVL", 5) == 0)
		env_s->value = ft_itoa(ft_atoi(value) + 1);
	else
		env_s->value = ft_strdup(value);
	free(value);
	env_s->key = ft_strdup(key);
	if (!env_s->key)
		return (free(env_s->key), NULL);
	node = ft_lstnew(env_s);
	if (!node)
		return (free(env_s->key), free(env_s), NULL);
	return (node);
}

void	add_env_node(t_list **env_list, char *key, char **env)
{
	t_list	*node;

	node = create_node(key, env);
	if (node)
		ft_lstadd_back(env_list, node);
}
