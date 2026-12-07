#include  <stdio.h>

/*int main()
{
	int fd[2];
	pipe(fd);
	write(fd[1], "hello", 12);
	close(fd[1]);
	char *s = get_next_line(fd[0]);
	printf("%s", s);
	free(s);
	close(fd[0]);
}*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

static int	g_malloc_count = 0;
static int	g_fail_on = -1;

void	*real_malloc(size_t size)
{
	return (malloc(size));
}

#define malloc debug_malloc

void	*debug_malloc(size_t size)
{
	g_malloc_count++;
	if (g_malloc_count == g_fail_on)
		return (NULL);
	return (real_malloc(size));
}

int	main(void)
{
	int		fd[2];
	char	*s;
	int		fail;

	fail = 1;
	while (fail <= 4)
	{
		g_malloc_count = 0;
		g_fail_on = fail;
		pipe(fd);
		write(fd[1], "hello\nworld\n", 12);
		close(fd[1]);
		s = get_next_line(fd[0]);
		printf("Fail on malloc #%d -> returned: %s\n", fail, s ? s : "NULL");
		free(s);
		close(fd[0]);
		fail++;
	}
	return (0);
}

