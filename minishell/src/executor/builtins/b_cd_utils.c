/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 15:55:06 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static char	*resolve_home(t_minishell *ms)
{
	char	*home;

	home = ms_get_env(ms, "HOME");
	if (home == NULL)
	{
		ft_putstr_fd("no HOME env variable set\n", STDERR_FILENO);
		ms->last_exit_status = 1;
		return (NULL);
	}
	return (home);
}

static char	*resolve_oldpwd(t_minishell *ms)
{
	char	*old_pwd;

	old_pwd = ms_get_env(ms, "OLDPWD");
	if (old_pwd == NULL)
	{
		ft_putstr_fd("no OLDPWD env variable set\n", STDERR_FILENO);
		ms->last_exit_status = 1;
		return (NULL);
	}
	return (old_pwd);
}

char	*resolve_new_path(t_minishell *ms, char **args)
{
	char	*new_path;

	new_path = NULL;
	if (args && args[0] && args[1])
	{
		ft_putstr_fd(" too many arguments\n", STDERR_FILENO);
		ms->last_exit_status = 1;
		return (NULL);
	}
	if (args != NULL && args[0] != NULL)
		new_path = args[0];
	if (new_path == NULL)
		new_path = resolve_home(ms);
	else if (ft_strncmp(new_path, "~", 1) == 0)
		new_path = resolve_home(ms);
	else if (ft_strncmp(new_path, "-", 1) == 0)
		new_path = resolve_oldpwd(ms);
	else
		new_path = ft_strdup(new_path);
	return (new_path);
}

int	search_in_matrix(char *str, char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return (-1);
	while (arr && arr[i])
	{
		if (ft_strncmp(str, arr[i], ft_strlen(arr[i])) == 0)
			return (i);
		i++;
	}
	return (-1);
}
