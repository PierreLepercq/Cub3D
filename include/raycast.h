/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plepercq <plepercq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:48:07 by plepercq          #+#    #+#             */
/*   Updated: 2026/12/15 19:48:02 by plepercq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCAST_H
# define RAYCAST_H

# include <stdlib.h>
# include <stdio.h>
# include "vector2.h"

typedef struct s_rc_data
{
	t_vec2		pos;
	t_vec2		raydir;
	t_vec2		cell;
	t_vec2		delta;
	t_vec2		step;
	t_vec2		side;
	short		axis_hit;
}				t_rc_data;

void	rc_step(t_rc_data *rc_ptr);
void	rc_side(t_rc_data *rc_ptr);
void	rc_dda(t_rc_data *rc_ptr, char **map);
float	raycast(t_vec2 pos, t_vec2 raydir, char **map);

#endif