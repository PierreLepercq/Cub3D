/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llepesqu <llepesqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 13:46:58 by llepesqu          #+#    #+#             */
/*   Updated: 2026/12/14 19:57:36 by llepesqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

bool check_extension(char *file)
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

int get_index(char **ptr)
{
	int i;
	int len;
	static const char *id[ID_COUNT + COLOR_COUNT] = {"NO", "SO", "WE", "EA", "F", "C"};
	
	i = 0;
	while (i < (ID_COUNT + COLOR_COUNT))
	{	
		len = ft_strlen(id[i]);
		if (!ft_strncmp(*ptr, id[i], len) && ft_isspace(*(*ptr + len)))
		{
			*ptr += len;
			return (i);
		}
		i++;
	}
	return (-1);
}

enum e_error parse_identifier(char *line, t_params *params, int index)
{
	char *tmp;
	
	if (!params->walls[index].path)
	{
		tmp = ft_strtrim(line, " \t\n");
		if (!tmp)
			return (ERR_SYS);
		if (*tmp == '\0')
		{
			free(tmp);
			return (ERR_EMPTY_PATH);
		}
		params->walls[index].path = tmp;
		return (ERR_NONE);
	}
	else
		return (ERR_DOUBLE);
}

bool check_digits(char *ptr)
{
	unsigned int i;

	i = 0;
	while (ft_isdigit(ptr[i]) || ptr[i] == ',')
		i++;
	if (*ft_skip_spaces(ptr+i))
		return (FAILURE);
	return (SUCCESS);
}

bool check_rgb_format(char **tab)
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

enum e_error parse_color(char *line, t_params *params, int index)
{
	char **tmp;

	if (params->color_set[index])
		return (ERR_DOUBLE);
	line = ft_skip_spaces(line);
	if (!check_digits(line))
		return (ERR_COL_1);
	if (ft_count_words(line, ',') != 3)
		return (ERR_COL_2);
	tmp = ft_split(line, ',');
	if (!tmp)
		return (ERR_SYS);
	if (!check_rgb_format(tmp))
	{
		ft_free_tab(tmp);
		return (ERR_COL_3);
	}
	params->colors[index] = argb(0, (unsigned char)ft_atoi(tmp[0]), (unsigned char)ft_atoi(tmp[1]), (unsigned char)ft_atoi(tmp[2]));
	params->color_set[index] = true;
	ft_free_tab(tmp);
	return (ERR_NONE);
}

enum e_error parse_line(char *line, t_params *params, int index)
{
	if (index < ID_COUNT)
		return (parse_identifier(line, params, index));
	return(parse_color(line, params, index - ID_COUNT));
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

int count_until_eof(int fd)
{
	char *line;
	int i;
	
	i = 0;
	while(1)
	{
		errno = 0;
		line = get_next_line(fd);
		if (!line)
		{
			if (errno)
				i = -1;
			break;
		}
		i++;
		free(line);
	}
	return (i);
}

int count_lines(char *file)
{
	int fd;
	int i;

	fd = open(file, O_RDONLY);
	if(fd < 0)
		return (-1);
	i = count_until_eof(fd);
	close(fd);
	return (i);
}

enum e_error expect_eof(int fd)
{
	char *line;
	
	errno = 0;
	line = get_next_line(fd);
	if (line)
	{
		free(line);
		if (count_until_eof(fd) == -1)
			return (ERR_SYS);
		return (ERR_FILE);
	}
	if (errno)
		return (ERR_SYS);
	return (ERR_NONE);
}

enum e_error fill_lines(int fd, char **lines, int n)
{
	int i;

	i = 0;
	while (i < n)
	{
		errno = 0;
		lines[i] = get_next_line(fd);
		if (!lines[i])
		{
			if (errno)
				return (ERR_SYS);
			return (ERR_FILE);
		}
		i++;
	}
	lines[i] = NULL;
	return (expect_eof(fd));
}

enum e_error file_to_tab(char *file, char ***file_data)
{
	int n;
	int fd;
	enum e_error err;

	*file_data = NULL;
	n = count_lines(file);
	if (n == -1)
		return (ERR_SYS);
	if (n == 0)
		return (ERR_EMPTY);
	*file_data = malloc(sizeof(char *) * (n + 1));
	if (!*file_data)
		return (ERR_SYS);
	fd = open(file, O_RDONLY);
	if (fd < 0)
	{
		free(*file_data);
		*file_data = NULL;
		return (ERR_SYS);
	}
	err = fill_lines(fd, *file_data, n);
	close(fd);
	return (err);
}

bool is_map(char *line)
{
	line = ft_skip_spaces(line);
	return(*line == '1');
}

bool check_double(t_params *params, int index)
{
	if (index >= ID_COUNT)
		return (params->color_set[index - ID_COUNT]);
	return (params->walls[index].path != NULL);
}

enum e_error parse_elements(t_parsing *data)
{
	int index;
	char *line;
	enum e_error err;


	while(data->lines[data->map_line] && !is_map(data->lines[data->map_line]))
	{
		
		line = ft_skip_spaces(data->lines[data->map_line]);
		if (!*line)
		{
			data->map_line++;
			continue;
		}
		index = get_index(&line);
		if (index < 0)
			return (ERR_UNKN);
		if (check_double(&data->params, index))
			return (ERR_DOUBLE);
		err = parse_line(line, &data->params, index);
		if (err)
			return (err);
		data->map_line++;
	}
	if (!data->lines[data->map_line])
		return (ERR_NO_MAP);
	if (!check_params(&data->params))
		return (ERR_NO_PARAM);
	return (ERR_NONE);
}

enum e_error parse_map(t_parsing *data)
{
	int i;
	int map_len;
	int map_width;

	map_len = 0;
	while(data->lines[data->map_line + (map_len++)]);
	i = 0;
	data->params.map = malloc(sizeof(char *) * (map_len + 1));
	if (!data->params.map)
		return (ERR_SYS);
	while(data->lines[data->map_line + i])// i < map_len
	{
		data->params.map[i] = ft_strtrim(data->lines[data->map_line + i], "\n");
		if (!data->params.map[i])
			return (ERR_SYS);
		map_width = ft_strlen(data->params.map[i]);
		if (map_width > data->params.map_width)
			data->params.map_width = map_width;
		i++;
	}
	data->params.map[i] = NULL;
	data->params.map_height = i;
	return (ERR_NONE);
}

enum e_error parse_file(char *file, t_parsing *data)
{
	enum e_error err;
	
	err = file_to_tab(file, &data->lines);
	if (!err)
		err = parse_elements(data);
	if (!err)
		err = parse_map(data);
	return (err);
}
