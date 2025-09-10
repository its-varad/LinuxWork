#include<stdio.h>
#include<stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

int main(int argc, char *argv[]){
    if(argc !=3){
        printf("Usage: %s <directory><num_files>\n", argv[0]);
        return 1;
    }
    char *dir = argv[1];
    int num_files = atoi(argv[2]);
    char filename[256];
    char data[4096];
    memset(data,'A',sizeof(data));
    mkdir(dir,0755);
    clock_t  start = clock();
    for(int i=0;i<num_files;i++){
        snprintf(filename,sizeof(filename),"%s/file_%d",dir,i);
        int fd = open(filename,O_CREAT | O_WRONLY,0644);
        if(fd==-1){
            perror("open");
            return 1;
        }
        write(fd,data,sizeof(data));
        close(fd);
    }
    clock_t end = clock();
    double time_taken=(double)(end-start)/CLOCKS_PER_SEC;
    printf("Crated %d small files in %f seconds\n",num_files,time_taken);
    return 0;

}
