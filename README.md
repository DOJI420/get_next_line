*This project has been created as part of the 42 curriculum by yibn-yah.*

<h1 align="center">get_next_line</h1>

## Description

**get_next_line** is a C programming project from the 42 / 1337 curriculum whose goal is to implement a function capable of reading and returning a single line at a time from a file descriptor (`fd`).

Because file reading via the `read()` system call operates in fixed byte chunks (`BUFFER_SIZE`) rather than line-by-line, this project introduces `static variables` in C to preserve unread data across consecutive function calls without losing context or leaking memory.

### Function Prototype & Behavior

```c
char	*get_next_line(int fd);
```

* **Return value:** A null-terminated string representing the next line **(including the terminating `\n` character, unless `EOF` is reached without one)**, or `NULL` when there is nothing left to read or an error occurs.

* **Project Files:**
  * `get_next_line.h` — Header file containing function prototypes, standard includes, and the fallback `BUFFER_SIZE` macro.
  * `get_next_line.c` — Core reading, line extraction, and stash management logic.
  * `get_next_line_utils.c` — Custom string manipulation helpers (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`).

---

## Algorithm & Technical Choices

To handle arbitrary buffer sizes (from `BUFFER_SIZE=1` up to large values like `10000000`) cleanly and without reading an entire file into memory at once, the algorithm uses a **persistent static stash** (`static char *stash`) divided into three distinct stages per call:

1. **Buffered Accumulation (`read_the_file`):**
   * Before calling `read()`, the function checks whether `stash` already contains a newline (`\n`) from a previous call. If so, it skips unnecessary I/O operations.
   * Otherwise, it allocates a temporary buffer of `BUFFER_SIZE + 1` bytes and reads from `fd` in a loop, appending each chunk to `stash` via `ft_strjoin` (while freeing the previous `stash`) until a `\n` is encountered or `read()` returns `0` (`EOF`).
2. **Line Extraction (`get_line`):**
   * Once `stash` holds a complete line or `EOF` is reached, `get_line` scans up to the first `\n` (or `\0`) and extracts that exact slice using `ft_substr`.
3. **Stash Trimming (`get_remained`):**
   * Any leftover characters after the extracted `\n` are sliced into a newly allocated string, the old `stash` is freed, and `stash` is updated to point to the remainder for the next `get_next_line()` call. If no characters remain, `stash` is freed and reset to `NULL`.

### Justification

* **Memory Efficiency:** Only one line plus at most one `BUFFER_SIZE` chunk resides in heap memory at any time, avoiding full-file buffering.
* **Modularity & Norm Compliance:** Splitting the workflow into `read_the_file`, `get_line`, `get_remained`, and `get_free` keeps each function concise (under 25 lines per 42 Norminette rules) and isolates error cleanup so any `malloc` or `read` failure safely frees allocated memory and returns `NULL`.

---

## Instructions

### Compilation

Compile the source files together with your own `main.c` test file, passing `-D BUFFER_SIZE=(number)` to set the read chunk size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

*(If `-D BUFFER_SIZE` is omitted, `get_next_line.h` defaults to `BUFFER_SIZE 67`.)*

### Execution & Usage Example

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
