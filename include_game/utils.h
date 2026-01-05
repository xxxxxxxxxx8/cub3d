/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:56:54 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 15:40:45 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "common.h"

double	normalize_angle(double angle);

long	get_current_time_ms(void);

int		clamp(int v, int min, int max);

#endif /* UTILS_H */
