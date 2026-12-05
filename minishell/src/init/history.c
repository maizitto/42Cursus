/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmasitto <mmasitto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 10:28:06 by mmasitto          #+#    #+#             */
/*   Updated: 2024/09/21 10:29:43 by mmasitto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ms_append_history(t_minishell *ms, char *line)
{
	t_list	*node;

	add_history(line);
	node = ms->history.old_cmds;
	while (node)
	{
		if (ft_strncmp((char *)node->content, line, ft_strlen(line)) == 0)
			return ;
		node = node->next;
	}
	if (ms->history.old_cmds == NULL)
		ms->history.old_cmds = ft_lstnew(ft_strdup(line));
	else
		ft_lstadd_front(&ms->history.old_cmds, ft_lstnew(ft_strdup(line)));
	ms->history.idx++;
}

char	*get_history_idx(t_minishell *ms, int idx)
{
	t_list	*node;
	int		i;

	node = ms->history.old_cmds;
	i = 0;
	while (node)
	{
		if (i == idx)
			return ((char *)node->content);
		node = node->next;
		i++;
	}
	return (NULL);
}

void	destroy_history(t_minishell *ms)
{
	if (ms->history.old_cmds != NULL)
		ft_lstclear(&ms->history.old_cmds, free);
	ms->history.old_cmds = NULL;
}

void	print_history(t_minishell *ms)
{
	t_list	*node;
	int		i;

	ft_printf("\nminishell history\n   -----------\n");
	node = ms->history.old_cmds;
	i = 0;
	while (node)
	{
		ft_printf("%d: %s\n", i++, (char *)node->content);
		node = node->next;
	}
	ft_printf("\n");
}
