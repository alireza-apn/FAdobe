/*
 * FAdobe v2.0.1 - Linux Native Utility (Portable C11)
 * One-shot converter for X11 & Wayland custom keyboard shortcuts.
 * Converts Persian Yeh (U+06CC / 0xDB 0x8C) <-> Arabic Yeh (U+064A / 0xD9 0x8A).
 *
 * Build:
 *   gcc -O2 -Wall -Wextra -o fadobe-linux-x86_64 linux/fadobe_linux.c
 */

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define FADOBE_VERSION "2.0.1"

/* UTF-8 byte sequences (both are 2 bytes, so conversion is safely in-place) */
#define PERSIAN_YEH_B0 0xDB
#define PERSIAN_YEH_B1 0x8C
#define ARABIC_YEH_B0  0xD9
#define ARABIC_YEH_B1  0x8A

static bool is_wayland(void) {
    const char *wl = getenv("WAYLAND_DISPLAY");
    if (wl && wl[0] != '\0') {
        return true;
    }
    const char *session = getenv("XDG_SESSION_TYPE");
    return session && strcmp(session, "wayland") == 0;
}

static bool command_exists(const char *cmd) {
    const char *path_env = getenv("PATH");
    if (!path_env || path_env[0] == '\0') {
        return false;
    }

    char *paths = strdup(path_env);
    if (!paths) {
        return false;
    }

    bool found = false;
    char *saveptr = NULL;
    for (char *dir = strtok_r(paths, ":", &saveptr); dir != NULL; dir = strtok_r(NULL, ":", &saveptr)) {
        size_t len = strlen(dir) + 1 + strlen(cmd) + 1;
        char *full = (char *)malloc(len);
        if (!full) {
            break;
        }
        snprintf(full, len, "%s/%s", dir, cmd);
        if (access(full, X_OK) == 0) {
            struct stat st;
            if (stat(full, &st) == 0 && !S_ISDIR(st.st_mode)) {
                found = true;
                free(full);
                break;
            }
        }
        free(full);
    }

    free(paths);
    return found;
}

/* Returns heap-allocated buffer on success (sets *out_len), or NULL on error. */
static unsigned char *run_capture(char *const argv[], size_t *out_len, int *exit_code) {
    int pipefd[2];
    if (pipe(pipefd) != 0) {
        return NULL;
    }

    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return NULL;
    }

    if (pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        int devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            dup2(devnull, STDERR_FILENO);
            close(devnull);
        }

        execvp(argv[0], argv);
        _exit(127);
    }

    close(pipefd[1]);

    size_t cap = 4096;
    size_t len = 0;
    unsigned char *buf = (unsigned char *)malloc(cap + 1);
    if (!buf) {
        close(pipefd[0]);
        waitpid(pid, NULL, 0);
        return NULL;
    }

    for (;;) {
        if (len + 2048 > cap) {
            cap *= 2;
            unsigned char *tmp = (unsigned char *)realloc(buf, cap + 1);
            if (!tmp) {
                free(buf);
                close(pipefd[0]);
                waitpid(pid, NULL, 0);
                return NULL;
            }
            buf = tmp;
        }
        ssize_t n = read(pipefd[0], buf + len, cap - len);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            free(buf);
            close(pipefd[0]);
            waitpid(pid, NULL, 0);
            return NULL;
        }
        if (n == 0) {
            break;
        }
        len += (size_t)n;
    }

    close(pipefd[0]);
    buf[len] = '\0';

    int status = 0;
    waitpid(pid, &status, 0);
    if (exit_code) {
        *exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    }
    if (out_len) {
        *out_len = len;
    }
    return buf;
}

/* Feeds stdin to command and redirects stdout/stderr to /dev/null so clipboard daemons never hang pipes. */
static bool run_feed(char *const argv[], const unsigned char *data, size_t len) {
    int pipefd[2];
    if (pipe(pipefd) != 0) {
        return false;
    }

    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return false;
    }

    if (pid == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        int devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            dup2(devnull, STDOUT_FILENO);
            dup2(devnull, STDERR_FILENO);
            close(devnull);
        }

        execvp(argv[0], argv);
        _exit(127);
    }

    close(pipefd[0]);

    size_t written = 0;
    while (written < len) {
        ssize_t n = write(pipefd[1], data + written, len - written);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        written += (size_t)n;
    }

    close(pipefd[1]);

    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

static bool run_simple(char *const argv[]) {
    pid_t pid = fork();
    if (pid < 0) {
        return false;
    }
    if (pid == 0) {
        int devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            dup2(devnull, STDOUT_FILENO);
            dup2(devnull, STDERR_FILENO);
            close(devnull);
        }
        execvp(argv[0], argv);
        _exit(127);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

/* Converts UTF-8 Persian Yeh <-> Arabic Yeh in-place. Returns true if modified. */
static bool convert_yeh_utf8(unsigned char *buf, size_t len) {
    bool has_persian = false;
    bool has_arabic = false;

    for (size_t i = 0; i + 1 < len; ++i) {
        if (buf[i] == PERSIAN_YEH_B0 && buf[i + 1] == PERSIAN_YEH_B1) {
            has_persian = true;
            break;
        }
        if (buf[i] == ARABIC_YEH_B0 && buf[i + 1] == ARABIC_YEH_B1) {
            has_arabic = true;
        }
    }

    if (!has_persian && !has_arabic) {
        return false;
    }

    unsigned char from0 = has_persian ? PERSIAN_YEH_B0 : ARABIC_YEH_B0;
    unsigned char from1 = has_persian ? PERSIAN_YEH_B1 : ARABIC_YEH_B1;
    unsigned char to0   = has_persian ? ARABIC_YEH_B0  : PERSIAN_YEH_B0;
    unsigned char to1   = has_persian ? ARABIC_YEH_B1  : PERSIAN_YEH_B1;

    for (size_t i = 0; i + 1 < len; ++i) {
        if (buf[i] == from0 && buf[i + 1] == from1) {
            buf[i] = to0;
            buf[i + 1] = to1;
            i++;
        }
    }
    return true;
}

static void sleep_ms(long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

static int run_wayland(void) {
    if (!command_exists("wl-paste") || !command_exists("wl-copy")) {
        fprintf(stderr, "Error: install wl-clipboard (e.g. sudo apt install wl-clipboard)\n");
        return 1;
    }

    char *paste_cmd[] = { "wl-paste", "--primary", "--no-newline", NULL };
    size_t len = 0;
    int rc = 0;
    unsigned char *selected = run_capture(paste_cmd, &len, &rc);
    if (!selected || rc != 0 || len == 0) {
        free(selected);
        return 0;
    }

    if (!convert_yeh_utf8(selected, len)) {
        free(selected);
        return 0;
    }

    char *copy_cmd[] = { "wl-copy", NULL };
    if (!run_feed(copy_cmd, selected, len)) {
        fprintf(stderr, "Error: wl-copy failed.\n");
        free(selected);
        return 1;
    }
    free(selected);

    if (command_exists("wtype")) {
        sleep_ms(50);
        char *wtype_cmd[] = { "wtype", "-M", "ctrl", "-k", "v", "-m", "ctrl", NULL };
        run_simple(wtype_cmd);
    } else {
        fprintf(stderr, "Converted text copied to clipboard (install 'wtype' for auto-paste).\n");
    }
    return 0;
}

static int run_x11(void) {
    if (!command_exists("xclip") || !command_exists("xdotool")) {
        fprintf(stderr, "Error: install xclip and xdotool (e.g. sudo apt install xclip xdotool)\n");
        return 1;
    }

    char *backup_cmd[] = { "xclip", "-o", "-selection", "clipboard", NULL };
    size_t backup_len = 0;
    int backup_rc = 0;
    unsigned char *backup = run_capture(backup_cmd, &backup_len, &backup_rc);
    bool has_backup = (backup != NULL && backup_rc == 0);

    char *primary_cmd[] = { "xclip", "-o", "-selection", "primary", NULL };
    size_t len = 0;
    int rc = 0;
    unsigned char *selected = run_capture(primary_cmd, &len, &rc);
    if (!selected || rc != 0 || len == 0 || !convert_yeh_utf8(selected, len)) {
        free(selected);
        free(backup);
        return 0;
    }

    char *copy_cmd[] = { "xclip", "-i", "-selection", "clipboard", NULL };
    if (!run_feed(copy_cmd, selected, len)) {
        fprintf(stderr, "Error: xclip failed.\n");
        free(selected);
        free(backup);
        return 1;
    }
    free(selected);

    sleep_ms(50);
    char *paste_key[] = { "xdotool", "key", "--clearmodifiers", "ctrl+v", NULL };
    run_simple(paste_key);

    if (has_backup) {
        sleep_ms(250);
        run_feed(copy_cmd, backup, backup_len);
    }
    free(backup);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        if (strcmp(argv[1], "--about") == 0) {
            printf("FAdobe %s\nDeveloped with 🤍 by Alireza_apn\n", FADOBE_VERSION);
            return 0;
        }
        if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
            printf("FAdobe %s\nDeveloped with 🤍 by Alireza_apn\n", FADOBE_VERSION);
            return 0;
        }
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            printf("FAdobe %s - Convert Persian Yeh (U+06CC) <-> Arabic Yeh (U+064A)\n", FADOBE_VERSION);
            printf("Usage: fadobe-linux-x86_64 [--version | --about | --help]\n");
            printf("Bind this binary to Ctrl+Shift+X in your desktop keyboard shortcuts.\n");
            printf("Developed with 🤍 by Alireza_apn\n");
            return 0;
        }
    }

    return is_wayland() ? run_wayland() : run_x11();
}
