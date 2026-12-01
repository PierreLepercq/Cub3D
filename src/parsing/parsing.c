/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 13:46:58 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/01 22:24:09 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"


int check_extension(char *file)
{
	size_t len;
	size_t extension_len;

	extension_len = ft_strlen(FILENAME_EXTENSION);
	len = ft_strlen(file);
	if (len <= extension_len || 
		ft_strncmp(file + (len - extension_len), FILENAME_EXTENSION, extension_len))
		return (FAILURE);
	return (SUCCESS);
}

bool get_index(const char **id, char *ptr, int nb_elem, int *index)
{
	int i;
	int len;
	
	i = 0;
	ptr = ft_skip_spaces(ptr);
	while (i < nb_elem)
	{	
		len = ft_strlen(id[i]);
		if (!ft_strncmp(ptr, id[i], len) && ft_isspace(*(ptr + len)))
		{
			*index = i;
			return (SUCCESS);
		}
		i++;
	}
	return (FAILURE);
}

int parse_identifier(char *line, t_params *params, int index)
{
	line = ft_skip_spaces(line);
	if (!params->walls[index].path)
	{
		params->walls[index].path = ft_strtrim(line, " \t\n");
		return (SUCCESS);
	}
	else
	{
		ft_error("param has already been assigned.");
		return (FAILURE);
	}
}

int check_digits(char *ptr)
{
	unsigned int i;

	i = 0;
	while (ft_isdigit(ptr[i]) || ptr[i] == ',')
		i++;
	if (*ft_skip_spaces(ptr+i))
		return (FAILURE);
	return (SUCCESS);
}

int check_rgb_format(char **tab)
{
	int i;
	int tmp;

	i = 0;
	while (tab[i])
	{
		tmp = ft_atoi(tab[i]);
		if (tmp < 0 || tmp > 255)
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

int parse_color(char *line, t_params *params, int index)
{
	char **tmp;

	if (params->color_set[index])
	{
		ft_error("param has already been assigned.");
		return (FAILURE);
	}
	line = ft_skip_spaces(line);
	if (!check_digits(line))
		return (ft_error("Not a rgb format: colors must be hexadecimal"));
	if (ft_count_words(line, ',') != 3)
		return (ft_error("Not a rgb format: more or less than 3 colors specified"));
	tmp = ft_split(line, ',');
	if (!tmp)
		return (ft_error("split failed"));
	if (!check_rgb_format(tmp))
		return (ft_error("Not a rgb format: must be {[0;255],[0;255],[0;255]}"));
	params->colors[index] = argb(0, (unsigned char)ft_atoi(tmp[0]), (unsigned char)ft_atoi(tmp[1]), (unsigned char)ft_atoi(tmp[2]));
	params->color_set[index] = true;
	ft_free_tab(tmp);
	return (SUCCESS);
}

bool parse_line(char *ptr, t_params *params)
{
	static const char *id[ID_COUNT] = {"NO", "SO", "WE", "EA"};
	static const char *colors[COLOR_COUNT] = {"F", "C"};
	int index;

	if (get_index(id, ptr, ID_COUNT, &index))
		parse_identifier(ptr + ft_strlen(id[index]), params, index);
	else if (get_index(colors, ptr, COLOR_COUNT, &index))
		parse_color(ptr + ft_strlen(colors[index]), params, index);
	else
		return (FAILURE);
	return (SUCCESS);
}

bool check_params(t_params *params)
{
	int i;

	i = 0;
	while (i < COLOR_COUNT)
	{
		if (!params->color_set[i])
			return (FAILURE);
		i++;
	}
	i = 0;
	while (i < ID_COUNT)
	{
		if (!params->walls[i].path)
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

char *parse_elements(int fd, t_params *params)
{
	char *line;
	char *ptr;
	
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break;
		ptr = ft_skip_spaces(line);
		if (*ptr == '\n')
		{
			free(line);
			continue;
		}
		if (parse_line(ptr, params))
		{
			free(line);
			continue;
		}
		if (check_params(params))
			return (line);
		free(line);
	}
	return (NULL);
}

void parse_file(char *file, t_params *params)
{
	int fd;
	
	ft_bzero(params, sizeof(params));
	fd = open(file, O_RDONLY);
	ft_puterror(fd < 0, strerror(errno));
	if (!parse_elements(fd, params))
		ft_error("Parsing problem");
	close(fd);
}