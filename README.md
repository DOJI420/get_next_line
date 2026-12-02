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

To handle arbitrary buffer sizes (from `BUFFER_SIZE=1` up to large values like `10000000`) cleanly and without reading an entire file into memory at once, the algorithm uses a **persistent static stash** (`static char *stash`) divided into three distinct stages per call:

1. **Buffered Accumulation (`read_the_file`):**
   * Before calling `read()`, the function checks whether `stash` already contains a newline (`\n`) from a previous call. If so, it skips unnecessary I/O operations.
   * Otherwise, it allocates a temporary buffer of `BUFFER_SIZE + 1` bytes and reads from `fd` in a loop, appending each chunk to `stash` via `ft_strjoin` (while freeing the previous `stash`) until a `\n` is encountered or `read()` returns `0` (`EOF`).
2. **Line Extraction (`get_line`):**
   * Once `stash` holds a complete line or `EOF` is reached, `get_line` scans up to the first `\n` (or `\0`) and extracts that exact slice using `ft_substr`.
3. **Stash Trimming (`get_remained`):**
   * Any leftover characters after the extracted `\n` are sliced into a newly allocated string, the old `stash` is freed, and `stash` is updated to point to the remainder for the next `get_next_line()` call. If no characters remain, `stash` is freed and reset to `NULL`.

### Bonus: Multiple File Descriptors (`stash[fd]`)

To manage multiple open file descriptors simultaneously without losing each descriptor's reading state, the single static pointer is replaced with a **static array of pointers** (`static char *stash[1024]`):

* **Isolated State:** Each active file descriptor indexes its own dedicated stash slot (`stash[fd]`), preventing leftover bytes from one descriptor from overwriting or mixing with another.
* **Bounds & Leak Protection:** Calls validate `0 <= fd < 1024` before indexing the array to prevent out-of-bounds memory access, and safely free and reset `stash[fd]` to `NULL` upon `EOF` or error.

### Justification

* **Memory Efficiency:** Only one line plus at most one `BUFFER_SIZE` chunk resides in heap memory at any time, avoiding full-file buffering.
* **Modularity & Norm Compliance:** Splitting the workflow into `read_the_file`, `get_line`, `get_remained`, and `my_free` keeps each function concise (under 25 lines per 42 Norminette rules) and isolates error cleanup so any `malloc` or `read` failure safely frees allocated memory and returns `NULL`.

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