/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 09:40:12 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static int	cd(t_minishell *ms, char *new_path)
{
	struct stat	path_stat;

	if (stat(new_path, &path_stat) == 0 && S_ISDIR(path_stat.st_mode) == 0)
	{
		ft_putstr_fd(" No such file or directory\n", 2);
		ms->last_exit_status = 1;
		return (0);
	}
	if (chdir(new_path) != 0)
	{
		ft_putstr_fd(" No such file or directory\n", 2);
		ms->last_exit_status = 1;
		return (0);
	}
	return (1);
}

static void	update_pwd_env(t_minishell *ms)
{
	char	*new_path;
	char	*old_path;

	new_path = getcwd(NULL, PATH_MAX);
	if (new_path == NULL)
	{
		return ;
	}
	old_path = ms_get_env(ms, "PWD");
	ms_set_env(ms, "OLDPWD", old_path);
	ms_set_env(ms, "PWD", new_path);
	free(old_path);
	free(new_path);
}

void	b_cd(t_minishell *ms, char **args)
{
	char	*new_path;

	new_path = resolve_new_path(ms, args);
	if (new_path == NULL)
		return ;
	if (cd(ms, new_path) == 0)
	{
		free(new_path);
		return ;
	}
	free(new_path);
	update_pwd_env(ms);
}
