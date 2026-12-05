/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_errors.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/30 21:28:18 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ebt	*handle_error(t_minishell *ms, char *message)
{
	if (ms->last_exit_status == 0)
		ft_printf("%s\n", message);
	ms->last_exit_status = 1;
	return (NULL);
}

int	handle_error_command(t_minishell *ms, t_command *command,
		const char *msg, const char *msg2)
{
	if (ms->last_exit_status == 0)
		ft_printf("%s %s\n", msg, msg2);
	ms->last_exit_status = 1;
	free_cmd(command);
	return (1);
}

int	handle_error_redir(t_minishell *ms, t_command *command, t_redir *redir,
		const char *c)
{
	if (ms->last_exit_status == 0)
		ft_printf("Error: expected filename after '%s'\n", c);
	ms->last_exit_status = 1;
	free_cmd(command);
	free(redir->filename);
	free(redir);
	return (1);
}
