"""Check the console reader with a POSIX pipe and controlled write boundaries."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
source = (root / "code/sys/con_tty.c").read_text()
start = source.index("} else if (stdin_active) {") + len("} else ")
end = source.index("\nvoid CON_Print", start)

program = r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <unistd.h>

#define MAX_EDIT_LINE 256
#define Com_Printf printf
typedef int qboolean;
enum { qfalse, qtrue };

static qboolean stdin_active = qtrue;

static char *read_console(void) {
    static char text[MAX_EDIT_LINE];
''' + source[start:end] + r'''
static void send(int fd, const char *text, size_t length) {
    assert(write(fd, text, length) == (ssize_t)length);
}

int main(void) {
    int fd[2];
    char limit[MAX_EDIT_LINE - 1];
    char *line;

    assert(pipe(fd) == 0);
    assert(dup2(fd[0], STDIN_FILENO) == STDIN_FILENO);
    close(fd[0]);

    send(fd[1], "echo ", 5);
    assert(read_console() == NULL);
    send(fd[1], "split\nnext\n", 11);
    assert(strcmp(read_console(), "echo split") == 0);
    assert(strcmp(read_console(), "next") == 0);

    memset(limit, 'x', sizeof(limit));
    send(fd[1], limit, sizeof(limit));
    send(fd[1], "\n", 1);
    line = read_console();
    assert(line && strlen(line) == sizeof(limit));

    send(fd[1], limit, sizeof(limit));
    send(fd[1], "x", 1);
    assert(read_console() == NULL);
    send(fd[1], "tail\nvalid\n", 11);
    assert(strcmp(read_console(), "valid") == 0);

    send(fd[1], "last", 4);
    close(fd[1]);
    assert(read_console() == NULL);
    assert(strcmp(read_console(), "last") == 0);
    assert(read_console() == NULL);
}
'''

with tempfile.TemporaryDirectory() as directory:
    src = Path(directory) / "piped_console.c"
    exe = src.with_suffix("")
    src.write_text(program)
    subprocess.run(["cc", str(src), "-o", str(exe)], check=True)
    subprocess.run([exe], check=True)
