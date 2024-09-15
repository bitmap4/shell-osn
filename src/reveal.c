#include "reveal.h"

void print_file_info(struct stat file_stat, char *file_name, int is_exec) {
    // Print file permissions, number of links, owner, group, size, and modification time.
    fprintf(stdout, (S_ISDIR(file_stat.st_mode)) ? "d" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IRUSR) ? "r" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IWUSR) ? "w" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IXUSR) ? "x" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IRGRP) ? "r" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IWGRP) ? "w" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IXGRP) ? "x" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IROTH) ? "r" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IWOTH) ? "w" : "-");
    fprintf(stdout, (file_stat.st_mode & S_IXOTH) ? "x" : "-");

    fprintf(stdout, "\t%ld", file_stat.st_nlink);
    fprintf(stdout, "\t%s", getpwuid(file_stat.st_uid)->pw_name);
    fprintf(stdout, "\t%s", getgrgid(file_stat.st_gid)->gr_name);
    fprintf(stdout, "\t%ld", file_stat.st_size);
    
    char timebuf[80];
    strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&file_stat.st_mtime));
    fprintf(stdout, "\t%s", timebuf);

    if (is_exec) fprintf(stdout, "\t%s%s%s\n", GREEN, file_name, RESET);
    else if (S_ISDIR(file_stat.st_mode)) fprintf(stdout, "\t%s%s%s\n", BLUE, file_name, RESET);
    else fprintf(stdout, "\t%s%s%s\n", WHITE, file_name, RESET);
}

void reveal(char **argv) {
    char *path = ".";
    
    int flags[2] = {0, 0}, i = 1;
    while (argv[i]) {
        if (argv[i][0] == '-') {
            if (strchr(argv[i], 'a')) flags[0] = 1;
            if (strchr(argv[i], 'l')) flags[1] = 1;
            if (!flags[0] && !flags[1]) {
                fprintf(stderr, "reveal: invalid option -- '%s'\n", argv[i]);
                return;
            }
        }
        else path = argv[i];
        i++;
    }

    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!flags[0] && entry->d_name[0] == '.') continue;

        struct stat file_stat;
        char full_path[4096];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        stat(full_path, &file_stat);

        int is_exec = (file_stat.st_mode & S_IXUSR) && !S_ISDIR(file_stat.st_mode);
        
        if (flags[1]) {
            print_file_info(file_stat, entry->d_name, is_exec);
        } else {
            if (is_exec) fprintf(stdout, "%s%s%s\n", GREEN, entry->d_name, RESET);
            else if (S_ISDIR(file_stat.st_mode)) fprintf(stdout, "%s%s%s\n", BLUE, entry->d_name, RESET);
            else fprintf(stdout, "%s%s%s\n", WHITE, entry->d_name, RESET);
        }
    }

    closedir(dir);
}
