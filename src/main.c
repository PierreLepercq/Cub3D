/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plepercq <plepercq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 16:16:00 by plepercq          #+#    #+#             */
/*   Updated: 2026/12/23 17:19:58 by plepercq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// int	wrong_arg_count(void)
// {
// 	return(ft_error("Incorrect number of arguments (expected 2)\nUsage : ./cub3D scene_description_file\n"));
// }

// int	load_params_failed(char *game_file)
// {
// 	ft_error("Failed to load game parameters from file : ");
// 	ft_putstr_fd(2, game_file);
// 	ft_putstr_fd(2, "\n");
// 	return (2);
// }

// ------------------------------------

int	game_exit(t_game *game) // to be deprecated see ft_free_game in ft_free.c
{
	if (game->frame.img)
		mlx_destroy_image(game->mlx,game->frame.img);
	if (game->mlx_win)
		mlx_destroy_window(game->mlx, game->mlx_win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	return (SUCCESS);
}

void	move(t_game *g, int dir)
{
	(void)g;
	(void)dir;
}

void	rotate(t_game *g, int angle)
{
	(void)g;
	(void)angle;
	printf("rotate : %i\n", angle);
	g->player.angle += angle;
	printf("player angle : %i\n", g->player.angle);
	//draw_line(
	//	g->frame,
	//	vec2(500, 400),
	//	vec2(
	//		300 + (cos(get_current_time_ms() / 1000.) + 1) * 200,
	//		200 + (sin(get_current_time_ms() / 1000.) + 1) * 200),
	//	argb(0, 255, 255, 255)
	//);
}

void	draw_map(t_game *g)
{
	t_vec2	px;

	px = vec2(0, 0);
	while (px.y < (g->params.map_height * g->debug_scale))
	{
		px.x = 0;
		while (px.x < (g->params.map_width * g->debug_scale))
		{
			if (g->params.map[(int)(px.y / g->debug_scale)][(int)(px.x / g->debug_scale)] == '1')
				draw_pixel(g->frame, px, argb(100, 255, 255, 255));
			px.x++;
		}
		px.y++;
	}
	px = vec2(g->debug_scale, g->debug_scale);
	while (px.y < (g->params.map_height * g->debug_scale))
	{
		draw_line(g->frame, vec2(0, px.y), vec2((g->params.map_width * g->debug_scale), px.y), argb(0, 55, 55, 55));
		px.y += g->debug_scale;
	}
	while (px.x < (g->params.map_width * g->debug_scale))
	{
		draw_line(g->frame, vec2(px.x, 0), vec2(px.x, (g->params.map_height * g->debug_scale)), argb(0, 55, 55, 55));
		px.x += g->debug_scale;
	}
}

void	draw_cam(t_game *g)
{
	int		i;
	int		scale;
	t_vec2	ray;
	t_vec2	plane_center;
	t_vec2	plane_dir;

	scale = 30;
	plane_dir = vec2_perpendicular(g->player.dir);
	plane_center = vec2_add(g->player.pos, g->player.dir);
	draw_fillcircle_aa(
		g->frame,
		vec2_mult(g->player.pos, scale),
		5,
		argb(0, 255, 0, 0));
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, scale),
		vec2_mult(plane_center, scale),
		argb(0, 255, 0, 0));
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, scale),
		vec2_mult(vec2_add(plane_center, plane_dir), scale),
		argb(0, 255, 255, 255));
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, scale),
		vec2_mult(vec2_sub(plane_center, plane_dir), scale),
		argb(0, 255, 255, 255));
	draw_line(
		g->frame,
		vec2_mult(vec2_add(plane_center, plane_dir), scale),
		vec2_mult(vec2_sub(plane_center, plane_dir), scale),
		argb(0, 255, 255, 255));

	i = 0;
	while (i <= 3)
	{
		ray = vec2_sub(plane_center, plane_dir);
		draw_fillcircle_aa(
			g->frame,
			vec2_mult(ray, scale),
			5,
			argb(0, 0, 0, 255));
		ray = vec2_add(ray, vec2_mult(plane_dir, i/3.));
		draw_fillcircle_aa(
			g->frame,
			vec2_mult(ray, scale),
			3,
			argb(0, 0, 255, 255));
		draw_line(
			g->frame,
			vec2_mult(g->player.pos, scale),
			vec2_mult(ray, scale),
			argb(0, 0, 255, 0));
		i++;
	}
}

t_vec2	angle_to_relative_pos(int16_t ang)
{
	t_vec2	pos;

	ang = ang % 360;
	if (ang < 0)
		ang = 360 + ang;
	if (ang == 0)
		return (vec2(1, 0));
	if (ang == 90)
		return (vec2(0, 1));
	if (ang == 180)
		return (vec2(-1, 0));
	if (ang == 270)
		return (vec2(0, -1));
	pos = vec2(1, 1);
	if (ang > 180)
		pos.y = -1;
	if (ang > 90 && ang < 270)
		pos.x = -1;
	return (pos);
}

bool	is_int(float f)
{
	return (floorf(f) == f);
}

t_vec2	get_next_edges(t_vec2 pos, int16_t angle)
{
	t_vec2	edges;

	edges = angle_to_relative_pos(angle);
	if (edges.x == -1 && !is_int(pos.x))
	{
		printf("1\n");
		edges.x = 0;
	}
	if (edges.y == -1 && !is_int(pos.y))
	{
		printf("2\n");
		edges.y = 0;
	}
	edges = vec2_add(pos, edges);
	return (vec2((int)edges.x, (int)edges.y));
}

float	min(float a, float b)
{
	if (a < b)
		return (a);
	return (b);
}

/*
	raydir = vec2()
	angle = angle % 360;
	if (angle < 0)
		angle = 360 + angle;
	rad = angle * (M_PI / 180.);
	delta = vec2_sub(get_next_edges(pos, angle), pos);
	if (abs(angle % 180) == 0)
		return (fabsf(delta.x));
	if (abs(angle % 180) == 90)
		return (fabsf(delta.y));
	return (min(fabsf(delta.x / cosf(rad)), fabsf(delta.y / sinf(rad))));
}
*/

/*
	//pos = vec2_add(g->player.pos, vec2_mult(dir, hyp));
	printf("2 - %f\n", hyp);
	//pvec2(pos);

	pos = vec2_add(g->player.pos, vec2_mult(dir, hyp));
	delta = vec2_sub(get_next_edges(g), pos);
	pvec2(delta);
	if (abs(ang % 180) == 0)
		hyp += fabsf(delta.x);
	else if (abs(ang % 180) == 90)
		hyp += fabsf(delta.y);
	else
		hyp += min(delta.x / cos(rad), delta.y / sin(rad));

	printf("3 - %f\n", hyp);
	//pvec2(pos);

	//pvec2(vec2_add(g->player.pos, vec2_mult(dir, hyp)));

	//next_cell = pos;
	//if (ang > 90 && ang < 270)
	//	next_cell.x -= 1;
	//if (ang > 180)
	//	next_cell.y -= 1;
	
	pos = vec2_add(g->player.pos, vec2_mult(dir, hyp));
	ch = (int)(pos.y) * (WIN_WIDTH / 100) + (int)(pos.x);
	printf("INDEX = %i | NEXT_CELL = %c\n", ch, MAP[ch]);
	pos = vec2_add(vec2_mult(g->player.pos, 100), vec2_mult(dir, hyp * 100));
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, 100),
		pos,
		argb(0, 0, 255, 0)
	);

	//hyp = vec2(delta.x / cos(rad), delta.y / sin(rad));
	//pvec2(hyp);
	//if (hyp.x < hyp.y)
	//	printf("X\n");
	//else
	//	printf("Y\n");
	return (0.);
}
*/

float	ang_to_rad(int	angle)
{
	return (angle * (M_PI / 180.));
}

int	rad_to_ang(float rad)
{
	return (rad * (180. / M_PI));
}

int	game_loop(void *game)
{
	t_game	*g;
	float	rad;
	t_vec2	pos;
	t_vec2	dir;
	float	hyp1;
	//float	hyp2;

	g = game;

	draw_fillrect(
		g->frame,
		vec2(0, 0),
		vec2(WIN_WIDTH, WIN_HEIGHT),
		argb(0, 0, 0, 0));
		
	draw_map(g);
	//draw_cam(g);
	
	if (g->inputs.left)
		g->player.angle += 1;
	//g->player.dir = vec2_rotate(g->player.dir, -0.01);
	if (g->inputs.right)
		g->player.angle -= 1;
	//g->player.dir = vec2_rotate(g->player.dir, 0.01);

	//printf("Angle : %i\n", g->player.angle % 360);
	rad = g->player.angle * (M_PI / 180.);
	dir = vec2(cosf(rad), sinf(rad));
	//dir = g->player.dir;
	//pvec2(dir);

	if (g->inputs.forward)
		g->player.pos = vec2_add(g->player.pos, vec2_mult(dir, 0.1));
	if (g->inputs.backward)
		g->player.pos = vec2_add(g->player.pos, vec2_mult(dir, -0.1));
	
	draw_map(g);
	pos = vec2_mult(g->player.pos, g->debug_scale);
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, g->debug_scale),
		vec2_add(vec2_mult(g->player.pos, g->debug_scale), vec2_mult(dir, 1000)),
		argb(0, 50, 50, 50)
	);
	
	hyp1 = raycast(g->player.pos, dir, g->params.map);
	draw_line(
		g->frame,
		vec2_mult(g->player.pos, g->debug_scale),
		vec2_add(vec2_mult(g->player.pos, g->debug_scale), vec2_mult(dir, hyp1 * g->debug_scale)),
		argb(0, 0, 255, 0)
	);

	pos = vec2_add(g->player.pos, vec2_mult(dir, hyp1));
	//pvec2(pos);

	draw_fillcircle_aa(
		g->frame,
		vec2_mult(pos, g->debug_scale),
		5,
		argb(0, 0, 255, 0)
	);

	/*
	hyp2 = raycast(pos, g->player.angle);
	draw_line(
		g->frame,
		vec2_mult(pos, g->debug_scale),
		vec2_add(vec2_mult(pos, g->debug_scale), vec2_mult(dir, hyp2 * g->debug_scale)),
		argb(0, 0, 0, 255)
	);


	draw_fillcircle_aa(
		g->frame,
		vec2_mult(g->player.pos, g->debug_scale),
		g->debug_scale/5,
		argb(0, 255, 0, 0)
	);
	*/

	//draw_fillcircle_aa(
	//	g->frame,
	//	vec2(
	//		300 + (cos(get_current_time_ms() / 1000.) + 1) * 200,
	//		200 + (sin(get_current_time_ms() / 1000.) + 1) * 200),
	//	20,
	//	argb(0, 255, 255, 255)
	//);
	mlx_put_image_to_window(g->mlx, g->mlx_win, g->frame.img, 0, 0);
	return (0);
}

int	keydown_hook(int keysym, void *game)
{
	t_game	*g;

	g = game;
	if (keysym == 'w' || keysym == KEY_UP)
		g->inputs.forward = true;
	if (keysym == 'a' || keysym == KEY_LEFT)
		g->inputs.left = true;
	if (keysym == 's' || keysym == KEY_DOWN)
		g->inputs.backward = true;
	if (keysym == 'd' || keysym == KEY_RIGHT)
		g->inputs.right = true;
	if (keysym == K_ESC)
		mlx_loop_end(((t_game *)game)->mlx);
	return (0);
}

int	keyup_hook(int keysym, void *game)
{
	t_game	*g;

	g = game;
	if (keysym == 'w' || keysym == KEY_UP)
		g->inputs.forward = false;
	if (keysym == 'a' || keysym == KEY_LEFT)
		g->inputs.left = false;
	if (keysym == 's' || keysym == KEY_DOWN)
		g->inputs.backward = false;
	if (keysym == 'd' || keysym == KEY_RIGHT)
		g->inputs.right = false;
	return (0);
}

int	mlx_window_init(t_game *game)
{
	game->mlx_win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, WIN_TITLE);
	if (!game->mlx_win)
		return (ft_error("window initialization failed.\n"));
	//mlx_key_hook(game->mlx_win, key_hook, game);
	mlx_hook(game->mlx_win, ON_KEYDOWN, (1L << 0), keydown_hook, game);
	mlx_hook(game->mlx_win, ON_KEYUP, (1L << 1), keyup_hook, game);
	mlx_hook(game->mlx_win, 17, 0L, (void *)mlx_loop_end, game->mlx);
	mlx_loop_hook(game->mlx, game_loop, game);
	return (SUCCESS);
}

enum e_error game_init(t_game *game, t_parsing *data)
{
	ft_bzero(game, sizeof(t_game));
	game->mlx = mlx_init();
	if (!game->mlx)
		return (ERR_MLX);
	game->player.pos = vec2(4, 4);
	game->player.dir = vec2(1, 0);
	game->player.angle = -90;
	game->params = data->params;
	return (mlx_window_init(game));
}

int	game_launch(t_game *game)
{
	//char	*dst;
	//int		h;
	//int		w;

	printf("COUCOU\n");
	game->debug_scale = (int)min(WIN_WIDTH / game->params.map_width, WIN_HEIGHT / game->params.map_height);
	game->frame.img = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->frame.img)
		return (ft_error("image initialization failed\n"));
	game->frame.size = vec2(WIN_WIDTH, WIN_HEIGHT);
	game->frame.addr = mlx_get_data_addr(game->frame.img, &game->frame.bits_per_pixel, &game->frame.line_length, &game->frame.endian);

	//draw_fillcircle_aa(((t_game *)game)->frame, vec2(200, 200), 100, argb(100, 255, 0, 0));

	mlx_put_image_to_window(game->mlx, game->mlx_win, game->frame.img, 0, 0);
	mlx_loop(game->mlx);
	return (SUCCESS);
}

int	main(int argc, char **argv)
{
	t_parsing		data;
	t_game			game;
	enum e_error 	err;

	(void)argc;
	//if (argc != 2)
	//	return (wrong_arg_count(argc));
	//if (!load_game_params(g, argv[1]))
	//	return (load_params_failed(argv[1]));
    ft_bzero(&data, sizeof(data));
	err = parse_file(argv[1], &data);
	if (err)
	{
		printf("ERROR PARSING : %i\n", err);
		return (0);
	}
	if (game_init(&game, &data))
	{
		//get_next_hit(vec2f(0, 0), vec2f(1, 2));
		game_launch(&game);
	}
	game_exit(&game);
	return (0);
}
