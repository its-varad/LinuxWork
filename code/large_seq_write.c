#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE (1024 * 1024)  // 1MB
#define FILE_SIZE (10LL * 1024 * 1024 * 1024)  // 10GB

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    char *filename = argv[1];
    char *buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("malloc");
        return 1;
    }
    memset(buffer, 'B', BUFFER_SIZE);

    int fd = open(filename, O_CREAT | O_WRONLY, 0644);
    if (fd == -1) {
        perror("open");
        free(buffer);
        return 1;
    }

    clock_t start = clock();
    long long bytes_written = 0;
    while (bytes_written < FILE_SIZE) {
        ssize_t written = write(fd, buffer, BUFFER_SIZE);
        if (written == -1) {
            perror("write");
            close(fd);
            free(buffer);
            return 1;
        }
        bytes_written += written;
    }
    fsync(fd);
    close(fd);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    double throughput = (double)FILE_SIZE / (1024 * 1024 * time_taken);  // MB/s
    printf("Wrote %lld bytes sequentially in %f seconds (%.2f MB/s)\n", FILE_SIZE, time_taken, throughput);
    free(buffer);
    return 0;
}