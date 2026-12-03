*This project has been created as part of the 42 curriculum by yibn-yah.*

<h1 align="center" style="font-size: 45px;">get_next_line</h1>

## Description

**get_next_line** is a C programming project from the 42 / 1337 curriculum whose goal is to implement a function capable of reading and returning a single line at a time from a file descriptor (`fd`).

Because file reading via the `read()` system call operates in fixed byte chunks (`BUFFER_SIZE`) rather than line-by-line, this project introduces `static variables` in C to preserve unread data across consecutive function calls without losing context or leaking memory.

### Function Prototype & Behavior

```c
char	*get_next_line(int fd);
```

* **Return value:** A null-terminated string representing the next line **(including the terminating `\n` character, unless `EOF` is reached without one)**, or `NULL` when there is nothing left to read or an error occurs.

* **Mandatory Project Files:**
  * `get_next_line.h` — Header file containing function prototypes, standard includes, and the fallback `BUFFER_SIZE` macro.
  * `get_next_line.c` — Core reading, line extraction, and stash management logic.
  * `get_next_line_utils.c` — Custom string manipulation helpers (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`).

* **Bonus Project Files (Multiple File Descriptors):**
  * `get_next_line_bonus.h` — Header file for the multi-FD implementation.
  * `get_next_line_bonus.c` — Multi-descriptor reading and per-FD stash management logic.
  * `get_next_line_utils_bonus.c` — String manipulation helper functions for the bonus build.

---

## Algorithm & Technical Choices

To handle any buffer size (from `BUFFER_SIZE=1` up to values like `10000000`) without loading a whole file into memory, the algorithm keeps a persistent static stash (`static char *stash`) and works in three stages per call. It first rejects invalid input: `BUFFER_SIZE < 1`, a negative fd, or `read(fd, 0, 0) < 0` (closed or invalid fd). In those cases it frees the stash and returns `NULL`, so a closed fd never returns leftover text.

1. **Buffered accumulation (`read_the_file`)**
   * If `stash` already contains a newline from a previous call, it skips `read()` entirely.
   * Otherwise it allocates a temporary buffer of `BUFFER_SIZE + 1` bytes and reads from `fd` in a loop, appending each chunk to `stash` through `ft_strjoin`. `ft_strjoin` tracks the length and capacity of the stash and doubles the capacity (freeing the old block) only when it runs out of room, so building a long line is linear instead of quadratic.
   * The loop stops when a chunk contains `\n` or `read()` returns `0` (EOF). Only the new chunk is scanned for `\n`, since the stash had none before.
2. **Line extraction (`get_line`)**
   * Scans up to the first `\n` (or `\0`) and copies that slice, including the `\n`, with `ft_substr`. It returns `NULL` if the stash is empty.
3. **Stash trimming (`get_remained`)**
   * Copies whatever follows the `\n` into a new string, frees the old stash, and keeps the remainder for the next call. If nothing remains, the stash is freed and reset to `NULL`.

## Bonus: Multiple File Descriptors

The single static pointer becomes a static array (`static char *stash[1024]`):

* **Isolated state:** each fd uses its own slot (`stash[fd]`), so leftover bytes from one file never mix with another.
* **Bounds protection:** the fd is checked against `0 <= fd < 1024` before the array is indexed, and `stash[fd]` is freed and reset to `NULL` on EOF or error.

## Justification

* **Memory:** memory depends on the length of the current line plus at most one extra chunk. The stash can be up to about twice the line length because of the capacity doubling. The whole file is never loaded.
* **Modularity and Norm:** the work is split into `read_the_file`, `get_line`, `get_remained` and `my_free`, and every function is at most 25 lines. Every allocation failure frees what was allocated and returns `NULL`.
* **Known limit:** if the caller stops reading before EOF, the leftover in the static stash stays allocated until the program exits. It is still reachable, not lost.

---

## Instructions

### Compilation

Compile the source files together with your own `main.c` test file, passing `-D BUFFER_SIZE=(number)` to set the read chunk size:

**Mandatory:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```

*(If `-D BUFFER_SIZE` is not used while compiling, the header defaults to `BUFFER_SIZE 67`.)*

### Execution & Usage Example

**Single File Descriptor:**
```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("sample.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("Line: %s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

**Multiple File Descriptors (Bonus):**
```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int	main(void)
{
	int		fd1;
	int		fd2;
	char	*line;

	fd1 = open("file1.txt", O_RDONLY);
	fd2 = open("file2.txt", O_RDONLY);

	line = get_next_line(fd1); //
	printf("fd1: %s", line);   // <--line1 in file1
	free(line);                //

	line = get_next_line(fd2); //
	printf("fd2: %s", line);   // <--line1 in file2
	free(line);                //

	line = get_next_line(fd1); //
	printf("fd1: %s", line);   // <--line2 in file1
	free(line);                //

	close(fd1);
	close(fd2);
	return (0);
}
```

Run the compiled binary:

```bash
./gnl
```

---

## Resources

### Classic References

* **Linux Manual Pages:** `man 2 read`, `man 2 open`, `man 3 malloc`, `man 3 free`.
* **GNU C Manual — Static Variables:** [Storage Class Specifiers (`static`)](https://gnu.org).
* **42 Docs / Guides:** `get_next_line` subject PDF.

### Use of AI

AI assistance was used during the development of this project strictly for:

* **Documentation & Formatting:** Structuring and drafting this `README.md` according to the 42 project documentation guidelines.
* **Code Review & Debugging:** Reviewing edge cases around memory allocation, `BUFFER_SIZE` boundaries, and static pointer cleanup.