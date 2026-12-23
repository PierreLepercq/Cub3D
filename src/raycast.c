/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plepercq <plepercq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:47:09 by plepercq          #+#    #+#             */
/*   Updated: 2026/12/23 15:04:48 by plepercq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycast.h"

void	rc_step(t_rc_data *rc_ptr)
{
	t_rc_data	rc;

	rc = *rc_ptr;
	rc.step = vec2(1, 1);
	if (rc.raydir.x < 0)
		(rc.step).x = -1;
	if (rc.raydir.y < 0)
		(rc.step).y = -1;
}

void	rc_side(t_rc_data *rc_ptr)
{
	t_rc_data	rc;

	rc = *rc_ptr;
	if (rc.raydir.x > 0)
		rc.side.x = (rc.cell.x + 1.0 - rc.pos.x) * rc.delta.x;
	else
		rc.side.x = (rc.pos.x - rc.cell.x) * rc.delta.x;
	if (rc.raydir.y > 0)
		rc.side.y = (rc.cell.y + 1.0 - rc.pos.y) * rc.delta.y;
	else
		rc.side.y = (rc.pos.y - rc.cell.y) * rc.delta.y;
}

void	rc_dda(t_rc_data *rc_ptr, char **map)
{
	t_rc_data	rc;
	int			is_wall;

	rc = *rc_ptr;
	is_wall = map[(int)rc.cell.y][(int)rc.cell.x];
	return ;
	while (is_wall == 0)
	{
		if (rc.side.x < rc.side.y)
		{
			rc.side.x += rc.delta.x;
			rc.cell.x += rc.step.x;
			rc.axis_hit = 0;
		}
		else
		{
			rc.side.y += rc.delta.y;
			rc.cell.y += rc.step.y;
			rc.axis_hit = 1;
		}
		if (map[(int)rc.cell.y][(int)rc.cell.x] > '0')
			is_wall = 1;
	}
}

float	raycast(t_vec2 pos, t_vec2 raydir, char **map)
{
	t_rc_data	rc;

	rc.pos = pos;
	rc.raydir = raydir;
	rc.axis_hit = 0;
	rc.cell = vec2((int)pos.x, (int)pos.y);
	rc.delta = vec2(1e30, 1e30);
	if (raydir.x != 0)
		rc.delta.x = fabsf(1 / raydir.x);
	if (raydir.y != 0)
		rc.delta.y = fabsf(1 / raydir.y);
	rc_step(&rc);
	rc_side(&rc);
	rc_dda(&rc, map);
	if (rc.axis_hit == 1)
		return (rc.side.x);
	return (rc.side.y);
}
