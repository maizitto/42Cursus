/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/05 09:59:33 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	handle_and(t_minishell *ms, t_ebt *ebt)
{
	int	l_status;
	int	r_status;

	l_status = 1;
	r_status = 1;
	l_status = execute(ms, ebt->left);
	if (l_status == 1)
		r_status = execute(ms, ebt->right);
	return (l_status && r_status);
}

static int	handle_or(t_minishell *ms, t_ebt *ebt)
{
	int	l_status;
	int	r_status;

	l_status = 1;
	r_status = 1;
	l_status = execute(ms, ebt->left);
	if (l_status == 0)
		r_status = execute(ms, ebt->right);
	return (l_status || r_status);
}

static int	handle_semicolon(t_minishell *ms, t_ebt *ebt)
{
	int	r_status;

	r_status = 1;
	execute(ms, ebt->left);
	r_status = execute(ms, ebt->right);
	return (r_status);
}

int	execute(t_minishell *ms, t_ebt *ebt)
{
	if (!ebt)
		return (0);
	if (ebt->type == EBT_OP_COMMAND)
		return (fork_and_exec(ms, ebt->command));
	else if (ebt->type == EBT_OP_PIPE)
		return (exec_pipe(ms, ebt->left, ebt->right));
	else if (ebt->type == EBT_OP_AND)
		return (handle_and(ms, ebt));
	else if (ebt->type == EBT_OP_OR)
		return (handle_or(ms, ebt));
	else if (ebt->type == EBT_OP_SEMICOLON)
		return (handle_semicolon(ms, ebt));
	else if (ebt->type == EBT_OP_SUBSHELL)
		return (execute(ms, ebt->left));
	else
	{
		ft_putstr_fd("Unsupported operation\n", STDERR_FILENO);
		return (0);
	}
}

void	executor(t_minishell *ms)
{
	t_ebt	*ebt;

	ebt = ms->ebt;
	execute(ms, ebt);
	return ;
}
