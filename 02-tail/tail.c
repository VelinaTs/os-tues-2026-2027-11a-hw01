#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int write_all(int fd, const char *buf, ssize_t len, const char *prog_name) {
    ssize_t written = 0;
    while (written < len) {
        ssize_t w = write(fd, buf + written, len - written);
        if (w < 0) {
            fprintf(stderr, "%s: error writing 'standard output': %s\n",
                    prog_name, strerror(errno));
            return -1;
        }
        written += w;
    }
    return 0;
}

int main(int argc, char const *argv[]) {
    int first_printed = 1;

    for (int i = 1; i < argc; i++) {
        int fd = open(argv[i], O_RDONLY);
        if (fd < 0) {
            fprintf(stderr, "%s: cannot open '%s' for reading: %s\n",
                    argv[0], argv[i], strerror(errno));
            continue;
        }

        char probe;
        if (read(fd, &probe, 1) < 0) {
            fprintf(stderr, "%s: error reading '%s': %s\n",
                    argv[0], argv[i], strerror(errno));
            close(fd);
            continue;
        }

        if (argc > 2) {
            if (!first_printed) {
                if (write_all(1, "\n", 1, argv[0]) < 0) { close(fd); return 1; }
            }
            char header[512];
            int hlen = snprintf(header, sizeof(header), "==> %s <==\n", argv[i]);
            if (write_all(1, header, hlen, argv[0]) < 0) { close(fd); return 1; }
        }
        first_printed = 0;

        off_t size = lseek(fd, 0, SEEK_END);
        if (size == 0) {
            close(fd);
            continue;
        }

        off_t pos = size - 1;
        int newlines = 0;
        char c;

        while (pos >= 0) {
            lseek(fd, pos, SEEK_SET);
            if (read(fd, &c, 1) < 0) {
                fprintf(stderr, "%s: error reading '%s': %s\n",
                        argv[0], argv[i], strerror(errno));
                break;
            }
            if (c == '\n' && pos != size - 1) {
                newlines++;
                if (newlines == 10) {
                    pos++;
                    break;
                }
            }
            pos--;
        }
        if (pos < 0) pos = 0;

        lseek(fd, pos, SEEK_SET);
        char buf[4096];
        ssize_t r;
        while ((r = read(fd, buf, sizeof(buf))) > 0) {
            if (write_all(1, buf, r, argv[0]) < 0) {
                close(fd);
                return 1;
            }
        }
        if (r < 0) {
            fprintf(stderr, "%s: error reading '%s': %s\n",
                    argv[0], argv[i], strerror(errno));
        }

        close(fd);
    }

    return 0;
}