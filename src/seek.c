#include "seek.h"

int seekcmd(const char *directory, const char *search_term, int d, int f, int e) {
    int found = 0;

    // An array of paths; must be NULL-terminated
    char *paths[] = {(char *)directory, NULL};
    
    // Open the file hierarchy
    FTS *file_system = fts_open(paths, FTS_NOCHDIR | FTS_PHYSICAL, NULL);
    if (!file_system) panic("fts_open");

    FTSENT *node, *prev;

    while ((node = fts_read(file_system))) {
        if (d && node->fts_info != FTS_D) continue;
        if (f && node->fts_info != FTS_F) continue;

        // Extract the filename from the path
        char *filename = node->fts_name;

        // Find the first occurrence of '.'
        char *dot_position = strchr(filename, '.');

        // Calculate the length of the substring before the first full stop
        size_t prefix_len = dot_position ? (size_t)(dot_position - filename) : strlen(filename);

        // Compare the search term with the prefix
        if (strncmp(filename, search_term, prefix_len) == 0 && strlen(search_term) == prefix_len) {
            found++;
            prev = node;
            // replace home:directory with ~:. in cwd:node->fts_path
            char *path = (char *)malloc(2048);
            strcpy(path, node->fts_path);
            char *temp = (char *)malloc(2048);
            strcpy(temp, ".");
            strcat(temp, path + strlen(directory));
            strcpy(path, temp);
            free(temp);
            printf("%s\n", path);
            free(path);
        }
    }

    if (e && found == 1) {
        // if directory then hop to it, else show contents of the file like cat does
        if (prev->fts_info == FTS_D) {
            char *buf = "hop ";
            strcat(buf, prev->fts_path);
            runcmd(parsecmd(buf), 1);
        }
        else {
            FILE *file = fopen(prev->fts_path, "r");
            if (!file) panic("fopen");
            char c;
            while ((c = fgetc(file)) != EOF) putchar(c);
        }
    }

    // Close the file hierarchy
    fts_close(file_system);

    return found;
}

void seek(char *argv[]) {
    int flags[3] = {0, 0, 0}, i = 1;
    char *search_term = NULL, *directory = NULL;
    while (argv[i]) {
        if (argv[i][0] == '-') {
            if (strchr(argv[i], 'd')) flags[0] = 1;
            if (strchr(argv[i], 'f')) flags[1] = 1;
            if (strchr(argv[i], 'e')) flags[2] = 1;
            if (flags[0]&flags[1]) {
                fprintf(stderr, "seek: cannot use -d and -f together\n");
                return;
            }
            if (!flags[0] && !flags[1] && !flags[2]) {
                fprintf(stderr, "reveal: invalid option -- '%s'\n", argv[i]);
                return;
            }
        }
        else if (!search_term) search_term = argv[i];
        else directory = argv[i];
        i++;
    }

    if (directory) 
        "%d\n", seekcmd(directory, search_term, flags[0], flags[1], flags[2])
        ? 0 
        : fprintf(stdout, "seek: no files or directories found\n");
    else seekcmd(".", search_term, flags[0], flags[1], flags[2]) ? 0 : fprintf(stdout, "seek: no files or directories found\n");
}
