/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/04 06:38:23 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2024/11/06 17:15:50 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*two;

	if (!*lst || !del)
		return ;
	while (*lst)
	{
		two = (*lst);
		(*lst) = (*lst)->next;
		ft_lstdelone(two, del);
	}
	*lst = NULL;
}
