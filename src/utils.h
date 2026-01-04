/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:56:54 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:23:53 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "common.h"

double	normalize_angle(double angle);

long	get_current_time_ms(void);

int	clamp(int v , int min , int max);

#endif /* UTILS_H */
