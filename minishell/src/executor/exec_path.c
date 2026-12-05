/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:29:41 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_directory(char *command)
{
	struct stat	path_stat;

	if (stat(command, &path_stat) == 0 && S_ISDIR(path_stat.st_mode) == 1)
		return (1);
	return (0);
}

static char	*check_local_exec(char *command, int *exit_code)
{
	if (is_directory(command))
	{
		ft_putstr_fd(" Is a directory\n", STDERR_FILENO);
		*exit_code = 126;
		return (NULL);
	}
	if (check_file_permissions(command, X_OK) == FILE_NOT_FOUND_ERROR)
	{
		ft_putstr_fd(" No such file or directory\n", STDERR_FILENO);
		*exit_code = 127;
		return (NULL);
	}
	else if (check_file_permissions(command, X_OK) == PERMISSION_ERROR)
	{
		ft_putstr_fd(" Permission denied\n", STDERR_FILENO);
		*exit_code = 126;
		return (NULL);
	}
	if (access(command, F_OK | X_OK) == 0)
		return (ft_strdup(command));
	*exit_code = 127;
	ft_printf("command not found: %s\n", command);
	return (NULL);
}

static void	clean_cmd_not_found(char *cmd_path, int *exit_code,
		char *path_env, char **path_dirs)
{
	free(path_env);
	clean_matrix((void **)path_dirs);
	if (cmd_path != NULL)
		return ;
	*exit_code = 127;
	ft_putstr_fd(" command not found\n", STDERR_FILENO);
}

static char	*get_cmd_path_from_env(t_minishell *ms, char *command,
		int *exit_code)
{
	char	*path;
	char	*path_env;
	char	*cmd_path;
	char	**path_dirs;
	int		i;

	path_env = ms_get_env(ms, "PATH");
	path_dirs = ft_split(path_env, ':');
	if (!path_dirs)
		return (NULL);
	i = 0;
	cmd_path = NULL;
	while (path_dirs[i])
	{
		path = ft_strjoin(path_dirs[i++], "/");
		cmd_path = ft_strjoin(path, command);
		if (access(cmd_path, F_OK | X_OK) == 0)
			break ;
		free(path);
		free(cmd_path);
		cmd_path = NULL;
	}
	clean_cmd_not_found(cmd_path, exit_code, path_env, path_dirs);
	return (cmd_path);
}

char	*get_path_for_exec(t_minishell *ms, char *command, int *exit_code)
{
	char	*cmd_path;

	if (ft_strchr(command, '/'))
		return (check_local_exec(command, exit_code));
	cmd_path = get_cmd_path_from_env(ms, command, exit_code);
	return (cmd_path);
}
