/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 08:43:04 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/02 14:10:35 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*joined;
	size_t	i;
	size_t	j;

	if (s2 == NULL)
		return (NULL);
	if (s1 == NULL)
		s1 = "";
	joined = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (joined == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i] != '\0')
	{
		joined[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
	{
		joined[i + j] = s2[j];
		j++;
	}
	joined[i + j] = '\0';
	return (joined);
}

char	*ft_strdup(char *str)
{
	char	*dup;
	size_t	i;

	if (str == NULL)
		return (NULL);
	dup = malloc(ft_strlen(str) + 1);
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
	if (len > start - s_len)
		len = start - s_len;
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
