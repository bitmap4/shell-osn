#include "neonate.h"

void configure_terminal(struct termios *old_termios, int *old_flags) {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, old_termios);
    *old_flags = fcntl(STDIN_FILENO, F_GETFL, 0);

    new_termios = *old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    fcntl(STDIN_FILENO, F_SETFL, *old_flags | O_NONBLOCK);
}

void restore_terminal(const struct termios *old_termios, int old_flags) {
    tcsetattr(STDIN_FILENO, TCSANOW, old_termios);
    fcntl(STDIN_FILENO, F_SETFL, old_flags);
}

void neonate(char *argv[]) {

    if (argv[1] == 0 || argv[2] == 0) {
        printf("Usage: neonate [-n time]\n");
        return;
    }
    if (strcmp(argv[1], "-n") != 0) {
        printf("Usage: neonate [-n time]\n");
        return;
    }

    int time = atoi(argv[2]);
    if (time <= 0) {
        printf("Usage: neonate [-n time]\n");
        return;
    }

    struct termios old_termios;
    int old_flags;
    configure_terminal(&old_termios, &old_flags);

    printf("Neonate is running. Press x to exit.\n");

    while (1) {
        char c;
        if (read(STDIN_FILENO, &c, 1) > 0) {
            if (c == 'x') break;
        } else if (errno != EAGAIN && errno != EWOULDBLOCK) {
            perror("read");
            break;
        }
        // read proc/loadavg
        FILE *file = fopen("/proc/loadavg", "r");
        if (!file) {
            perror("Error reading /proc/loadavg");
            break;
        }
        int pid_latest;
        fscanf(file, "%*f %*f %*f %*d/%*d %d", &pid_latest);
        fclose(file);
        printf("%d\n", pid_latest);
        sleep(time);
    }

    restore_terminal(&old_termios, old_flags);
}