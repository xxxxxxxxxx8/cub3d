/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:54:36 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:23:49 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

// double	normalize_angle(double angle)
// {
// 	angle = angle % (2 * PI);
// 	if (angle < 0)
// 		angle = (2 * PI) + angle;
// 	return (angle);
// }

long get_current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
