/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 11:15:31 by mmasitto          #+#    #+#             */
/*   Updated: 2024/10/01 13:19:29 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static const t_builtin	*get_builtins(void)
{
	static const t_builtin	builtins[] = {{"echo", b_echo}, {"cd", b_cd},
	{"pwd", b_pwd}, {"credits", b_credits}, {"export", b_export},
	{"unset", b_unset}, {"env", b_env}, {"exit", b_exit}, {"clear", b_clear},
	{NULL, NULL}};

	return (builtins);
}

int	is_builtin(char *command)
{
	const t_builtin	*builtins;
	int				i;

	if (!command)
		return (0);
	builtins = get_builtins();
	i = 0;
	while (builtins[i].name)
	{
		if (ft_strncmp(command, builtins[i].name, ft_strlen(command) + 1) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	b_exec(t_minishell *ms, t_command *command)
{
	const t_builtin	*builtins;
	int				i;

	builtins = get_builtins();
	i = 0;
	while (builtins[i].name)
	{
		if (ft_strncmp(command->command, builtins[i].name,
				ft_strlen(command->command)) == 0)
		{
			if (handle_redir(ms, command) == 0)
			{
				ms->last_exit_status = 1;
				return ;
			}
			builtins[i].builtin_func(ms, command->args);
			return ;
		}
		i++;
	}
	ft_putstr_fd("Unknown builtin command\n", STDOUT_FILENO);
}
