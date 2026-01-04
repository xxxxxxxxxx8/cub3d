/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:54:27 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:23:37 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HOOKS_H
# define HOOKS_H

# include "common.h"

typedef struct s_input
{
	int	forward;
	int	backward;
	int	strafe_left;
	int	strafe_right;
	int	turn_left;
	int	turn_right;
	int	exit;
}	t_input;

int	on_key_press(int key, void *data);

int	on_key_release(int key, void *data);

int	on_destroy(void *data);

int	on_expose(void *data);

int	set_hooks(t_game *game);

#endif /* HOOKS_H */
