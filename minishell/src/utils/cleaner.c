/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 12:11:48 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 21:27:47 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	error(char *msg, int err_code)
{
	ft_printf("%s\n", msg);
	exit(err_code);
}

void	free_redir(void *ptr)
{
	t_redir	*redir;

	redir = (t_redir *)ptr;
	if (redir->filename)
		free(redir->filename);
	free(redir);
}

void	free_cmd(t_command *command)
{
	if (!command)
		return ;
	if (command->command)
		free(command->command);
	if (command->heredoc_word)
		free(command->heredoc_word);
	if (command->redirections)
		ft_lstclear(&command->redirections, &free_redir);
	clean_matrix((void **)command->args);
	free(command);
	command = NULL;
}

void	clean_ebt(t_ebt *ebt)
{
	if (ebt == NULL)
		return ;
	if (ebt->command)
		free_cmd(ebt->command);
	clean_ebt(ebt->left);
	clean_ebt(ebt->right);
	free(ebt);
}

void	clean_matrix(void **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
	arr = NULL;
}
