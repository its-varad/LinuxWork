#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <directory> <num_ops>\n", argv[0]);
        return 1;
    }
    char *base_dir = argv[1];
    int num_ops = atoi(argv[2]);
    char path[256], new_path[256];

    mkdir(base_dir, 0755);

    clock_t start = clock();
    for (int i = 0; i < num_ops; i++) {
        // Create dir
        snprintf(path, sizeof(path), "%s/dir_%d", base_dir, i);
        mkdir(path, 0755);
        // Touch file
        snprintf(path, sizeof(path), "%s/dir_%d/file_%d", base_dir, i, i);
        int fd = open(path, O_CREAT, 0644);
        close(fd);
        // Rename
        snprintf(new_path, sizeof(new_path), "%s/dir_%d/file_ren_%d", base_dir, i, i);
        rename(path, new_path);
        // Delete
        unlink(new_path);
        rmdir(path);
    }
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Performed %d metadata operations in %f seconds\n", num_ops, time_taken);
    return 0;
}
