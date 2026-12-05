/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 16:56:19 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_redir	*create_redir(void)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (redir == NULL)
		return (NULL);
	redir->filename = NULL;
	redir->from = RT_STDIN;
	redir->to = RT_STDOUT;
	return (redir);
}

t_command	*create_command(void)
{
	t_command	*command;

	command = malloc(sizeof(t_command));
	if (command == NULL)
		return (NULL);
	command->args = NULL;
	command->command = NULL;
	command->heredoc = false;
	command->heredoc_word = NULL;
	command->redirections = NULL;
	command->command = NULL;
	return (command);
}

t_ebt	*init_ebt(void)
{
	t_ebt	*ebt;

	ebt = malloc(sizeof(t_ebt));
	if (ebt == NULL)
		return (NULL);
	ebt->type = EBT_OP_COMMAND;
	ebt->command = NULL;
	ebt->left = NULL;
	ebt->right = NULL;
	return (ebt);
}
