/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:01:10 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*file_to_str(int fd)
{
	char	*ret;
	char	*line;
	char	*tmp;

	line = get_next_line(fd);
	ret = ft_strdup("");
	while (line != NULL)
	{
		tmp = ret;
		ret = ft_strjoin(tmp, line);
		free(line);
		free(tmp);
		line = get_next_line(fd);
	}
	return (ret);
}

int	check_file_permissions(const char *filepath, int flags)
{
	struct stat	file_stat;

	if (access(filepath, F_OK) != 0)
		return (FILE_NOT_FOUND_ERROR);
	if (stat(filepath, &file_stat) != 0)
		return (PERMISSION_ERROR);
	if (!S_ISREG(file_stat.st_mode))
		return (FILE_NOT_FOUND_ERROR);
	if (access(filepath, flags) != 0)
		return (PERMISSION_ERROR);
	return (PERMISSIONS_OK);
}
