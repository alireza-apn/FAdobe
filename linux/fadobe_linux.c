/*
 * FAdobe v2.1.0 - Linux Native Utility (Portable C11)
 * Supports X11 & Wayland with automatic fallback, desktop notifications,
 * and automatic GNOME/XFCE shortcut registration (--setup).
 *
 * Converts Persian Yeh (U+06CC / 0xDB 0x8C) <-> Arabic Yeh (U+064A / 0xD9 0x8A).
 *
 * Build:
 *   gcc -O2 -Wall -Wextra -o fadobe linux/fadobe_linux.c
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

#define FADOBE_VERSION "2.1.0"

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

static void notify_user(const char *title, const char *body) {
    if (!command_exists("notify-send")) {
        return;
    }
    char *cmd[] = { "notify-send", "-a", "FAdobe", "-i", "fadobe", (char *)title, (char *)body, NULL };
    run_simple(cmd);
}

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

static int run_clipboard_only(void) {
    if (is_wayland()) {
        if (!command_exists("wl-paste") || !command_exists("wl-copy")) {
            fprintf(stderr, "Error: install wl-clipboard (sudo apt install wl-clipboard)\n");
            notify_user("FAdobe", "بسته wl-clipboard نصب نیست.");
            return 1;
        }
        char *paste_cmd[] = { "wl-paste", "--no-newline", NULL };
        size_t len = 0;
        int rc = 0;
        unsigned char *text = run_capture(paste_cmd, &len, &rc);
        if (text && rc == 0 && len > 0 && convert_yeh_utf8(text, len)) {
            char *copy_cmd[] = { "wl-copy", NULL };
            run_feed(copy_cmd, text, len);
        }
        free(text);
        return 0;
    } else {
        if (!command_exists("xclip")) {
            fprintf(stderr, "Error: install xclip (sudo apt install xclip)\n");
            notify_user("FAdobe", "بسته xclip نصب نیست.");
            return 1;
        }
        char *paste_cmd[] = { "xclip", "-o", "-selection", "clipboard", NULL };
        size_t len = 0;
        int rc = 0;
        unsigned char *text = run_capture(paste_cmd, &len, &rc);
        if (text && rc == 0 && len > 0 && convert_yeh_utf8(text, len)) {
            char *copy_cmd[] = { "xclip", "-i", "-selection", "clipboard", NULL };
            run_feed(copy_cmd, text, len);
        }
        free(text);
        return 0;
    }
}

static int run_wayland(void) {
    if (!command_exists("wl-paste") || !command_exists("wl-copy")) {
        fprintf(stderr, "Error: install wl-clipboard (e.g. sudo apt install wl-clipboard)\n");
        notify_user("FAdobe", "لطفاً wl-clipboard را نصب کنید: sudo apt install wl-clipboard");
        return 1;
    }

    sleep_ms(120);

    /* Try primary selection first; fall back to normal clipboard if primary is empty */
    char *primary_cmd[] = { "wl-paste", "--primary", "--no-newline", NULL };
    size_t len = 0;
    int rc = 0;
    unsigned char *selected = run_capture(primary_cmd, &len, &rc);
    bool from_primary = (selected != NULL && rc == 0 && len > 0);

    if (!from_primary) {
        free(selected);
        char *clip_cmd[] = { "wl-paste", "--no-newline", NULL };
        selected = run_capture(clip_cmd, &len, &rc);
    }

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

    /* Attempt auto-paste with wtype (wlroots) if available */
    bool pasted = false;
    if (command_exists("wtype")) {
        sleep_ms(60);
        char *wtype_cmd[] = { "wtype", "-M", "ctrl", "-k", "v", "-m", "ctrl", NULL };
        pasted = run_simple(wtype_cmd);
    }

    if (!pasted) {
        notify_user("FAdobe", "متن تبدیل و در کلیپ‌بورد کپی شد (Ctrl+V بزنید)");
    }
    return 0;
}

static int run_x11(void) {
    if (!command_exists("xclip") || !command_exists("xdotool")) {
        fprintf(stderr, "Error: install xclip and xdotool (e.g. sudo apt install xclip xdotool)\n");
        notify_user("FAdobe", "لطفاً xclip و xdotool را نصب کنید: sudo apt install xclip xdotool");
        return 1;
    }

    /* Wait briefly for shortcut modifier keys (Ctrl+Shift+X) to be released */
    sleep_ms(140);

    char *backup_cmd[] = { "xclip", "-o", "-selection", "clipboard", NULL };
    size_t backup_len = 0;
    int backup_rc = 0;
    unsigned char *backup = run_capture(backup_cmd, &backup_len, &backup_rc);
    bool has_backup = (backup != NULL && backup_rc == 0);

    /* Try primary selection first */
    char *primary_cmd[] = { "xclip", "-o", "-selection", "primary", NULL };
    size_t len = 0;
    int rc = 0;
    unsigned char *selected = run_capture(primary_cmd, &len, &rc);

    /* Fallback: if primary is empty (e.g. Ctrl+A in browser/Electron), send Ctrl+C */
    if (!selected || rc != 0 || len == 0) {
        free(selected);
        selected = NULL;

        char *copy_cmd_empty[] = { "xclip", "-i", "-selection", "clipboard", NULL };
        run_feed(copy_cmd_empty, (const unsigned char *)"", 0);

        char *copy_key[] = { "xdotool", "key", "--clearmodifiers", "ctrl+c", NULL };
        run_simple(copy_key);
        sleep_ms(140);

        selected = run_capture(backup_cmd, &len, &rc);
    }

    if (!selected || rc != 0 || len == 0 || !convert_yeh_utf8(selected, len)) {
        free(selected);
        if (has_backup) {
            char *restore_cmd[] = { "xclip", "-i", "-selection", "clipboard", NULL };
            run_feed(restore_cmd, backup, backup_len);
        }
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

    sleep_ms(70);
    char *paste_key[] = { "xdotool", "key", "--clearmodifiers", "ctrl+v", NULL };
    run_simple(paste_key);

    if (has_backup) {
        sleep_ms(260);
        run_feed(copy_cmd, backup, backup_len);
    }
    free(backup);
    return 0;
}

static int setup_desktop_shortcut(void) {
    char exe_path[1024];
    ssize_t n = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
    if (n > 0) {
        exe_path[n] = '\0';
    } else {
        strncpy(exe_path, "fadobe", sizeof(exe_path) - 1);
        exe_path[sizeof(exe_path) - 1] = '\0';
    }

    char cmd_str[1200];
    snprintf(cmd_str, sizeof(cmd_str), "%s --once", exe_path);

    if (command_exists("gsettings")) {
        const char *schema = "org.gnome.settings-daemon.plugins.media-keys";
        const char *kb_path = "/org/gnome/settings-daemon/plugins/media-keys/custom-keybindings/fadobe/";
        const char *kb_schema = "org.gnome.settings-daemon.plugins.media-keys.custom-keybinding:/org/gnome/settings-daemon/plugins/media-keys/custom-keybindings/fadobe/";

        char *get_cmd[] = { "gsettings", "get", (char *)schema, "custom-keybindings", NULL };
        size_t len = 0;
        int rc = 0;
        unsigned char *existing = run_capture(get_cmd, &len, &rc);

        if (existing && rc == 0) {
            char *set_name[] = { "gsettings", "set", (char *)kb_schema, "name", "FAdobe (Convert Yeh)", NULL };
            char *set_cmd[]  = { "gsettings", "set", (char *)kb_schema, "command", cmd_str, NULL };
            char *set_bind[] = { "gsettings", "set", (char *)kb_schema, "binding", "<Control><Shift>x", NULL };
            run_simple(set_name);
            run_simple(set_cmd);
            run_simple(set_bind);

            if (strstr((const char *)existing, kb_path) == NULL) {
                char new_list[4096];
                const char *s = (const char *)existing;
                const char *rbracket = strrchr(s, ']');
                const char *lbracket = strchr(s, '[');
                if (lbracket && rbracket && rbracket > lbracket) {
                    bool empty = true;
                    for (const char *p = lbracket + 1; p < rbracket; ++p) {
                        if (*p != ' ' && *p != '\t' && *p != '\n') {
                            empty = false;
                            break;
                        }
                    }
                    if (empty) {
                        snprintf(new_list, sizeof(new_list), "['%s']", kb_path);
                    } else {
                        size_t prefix_len = (size_t)(rbracket - lbracket);
                        if (prefix_len > sizeof(new_list) - 256) {
                            prefix_len = sizeof(new_list) - 256;
                        }
                        snprintf(new_list, sizeof(new_list), "%.*s, '%s']", (int)prefix_len, lbracket, kb_path);
                    }
                    char *set_list[] = { "gsettings", "set", (char *)schema, "custom-keybindings", new_list, NULL };
                    run_simple(set_list);
                }
            }
            free(existing);
            printf("FAdobe shortcut (Ctrl+Shift+X) configured for GNOME!\n");
            printf("Developed with 🤍 by Alireza_apn\n");
            notify_user("FAdobe فعال شد", "میانبر Ctrl+Shift+X با موفقیت ثبت شد.\nDeveloped with 🤍 by Alireza_apn");
            return 0;
        }
        free(existing);
    }

    if (command_exists("xfconf-query")) {
        char *xfce_cmd[] = {
            "xfconf-query", "-c", "xfce4-keyboard-shortcuts",
            "-p", "/commands/custom/<Primary><Shift>x",
            "-n", "-t", "string", "-s", cmd_str, NULL
        };
        if (run_simple(xfce_cmd)) {
            printf("FAdobe shortcut (Ctrl+Shift+X) configured for XFCE!\n");
            printf("Developed with 🤍 by Alireza_apn\n");
            notify_user("FAdobe فعال شد", "میانبر Ctrl+Shift+X در XFCE ثبت شد.\nDeveloped with 🤍 by Alireza_apn");
            return 0;
        }
    }

    printf("FAdobe %s\n", FADOBE_VERSION);
    printf("Bind '%s' to Ctrl+Shift+X in your desktop Keyboard Shortcuts.\n", cmd_str);
    printf("Developed with 🤍 by Alireza_apn\n");
    notify_user("FAdobe", "دستور 'fadobe --once' را در تنظیمات کیبورد به Ctrl+Shift+X متصل کنید.");
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        if (strcmp(argv[1], "--once") == 0) {
            return is_wayland() ? run_wayland() : run_x11();
        }
        if (strcmp(argv[1], "--clipboard") == 0) {
            return run_clipboard_only();
        }
        if (strcmp(argv[1], "--setup") == 0) {
            return setup_desktop_shortcut();
        }
        if (strcmp(argv[1], "--about") == 0 || strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
            printf("FAdobe %s\nDeveloped with 🤍 by Alireza_apn\n", FADOBE_VERSION);
            return 0;
        }
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            printf("FAdobe %s - Convert Persian Yeh (U+06CC) <-> Arabic Yeh (U+064A)\n", FADOBE_VERSION);
            printf("Usage:\n");
            printf("  fadobe --once       Convert selected text once (use with Ctrl+Shift+X)\n");
            printf("  fadobe --setup      Auto-configure Ctrl+Shift+X shortcut (GNOME/XFCE)\n");
            printf("  fadobe --clipboard  Convert text currently in clipboard\n");
            printf("  fadobe --about      Show version and author info\n");
            printf("Developed with 🤍 by Alireza_apn\n");
            return 0;
        }
    }

    return is_wayland() ? run_wayland() : run_x11();
}
