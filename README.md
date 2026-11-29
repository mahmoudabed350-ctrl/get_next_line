*This project has been created as part of the 42 curriculum by mamutan.*

## Description
This project is about programming a function that returns a line read from a file descriptor. It introduces the concept of static variables in C programming and reinforces memory allocation and management. The `get_next_line` function can read iteratively from a file descriptor until the end of the file.

## Instructions
### Compilation
Compile the project with the required buffer size flag:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl
```
*You can change `42` to any positive integer.*

### Execution
Include `get_next_line.h` in your project and call the function in a loop to read a file line by line:
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return 0;
}
```

## Algorithm Justification
The algorithm reads chunks of `BUFFER_SIZE` into a dynamically allocated buffer. It appends the read chunk to a static array of pointers (allowing multiple file descriptors without losing their state) until a newline character `\n` or the End-Of-File (EOF) is encountered.
Once a newline or EOF is found:
1. It extracts the line (including the newline character) to return it.
2. It stores the remaining characters (after the newline) back into the static variable for the next call.
3. If EOF is reached and nothing is left, the static variable is freed and set to `NULL` to prevent memory leaks.
The use of a static array of size 4096 (`static char *saved[4096];`) gracefully handles multiple file descriptors while keeping the implementation to a single static variable, satisfying the bonus requirements.

## Resources
- C Programming documentation (read, malloc, free)
- AI usage: AI was used to draft the Norminette-compliant C code structure, refine memory management logic, and format this README in accordance with project constraints.
