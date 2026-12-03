/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 08:43:04 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/02 11:20:51 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	if (!str)
		return (0);
	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}

char	*ft_strjoin(char *s1, const char *s2, size_t *len, size_t *cap)
{
	char	*joined;
	size_t	buff_len;
	size_t	i;

	buff_len = ft_strlen(s2);
	if (*len + buff_len + 1 > *cap)
	{
		if (*cap == 0)
			*cap = 64;
		while (*len + buff_len + 1 > *cap)
			*cap = *cap * 2;
		joined = malloc(*cap);
		if (!joined)
			return (my_free(s1, NULL));
		i = -1;
		while (++i < *len)
			joined[i] = s1[i];
		free(s1);
		s1 = joined;
	}
	i = -1;
	while (++i <= buff_len)
		s1[*len + i] = s2[i];
	*len = *len + buff_len;
	return (s1);
}

char	*ft_strdup(char *str)
{
	char	*dup;
	size_t	i;

	if (str == NULL)
		return (NULL);
	dup = malloc(ft_strlen(str) + 1);
	if (dup == NULL)
		return (NULL);
	i = 0;
	while (str[i] != '\0')
	{
		dup[i] = str[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

char	*ft_strchr(const char *str, int c)
{
	unsigned char	find;
	size_t			i;

	find = (unsigned char)c;
	i = 0;
	if (str == NULL)
		str = "";
	while (str[i] != '\0')
	{
		if (str[i] == find)
			return ((char *)(str + i));
		i++;
	}
	if (find == '\0')
		return ((char *)(str + i));
	return (NULL);
}

char	*ft_substr(const char *str, unsigned int start, size_t len)
{
	char	*sub;
	size_t	i;
	size_t	s_len;

	if (str == NULL)
		return (NULL);
	s_len = ft_strlen(str);
	if (start > s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	sub = malloc((len + 1) * sizeof(char));
	if (sub == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = str[i + start];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
