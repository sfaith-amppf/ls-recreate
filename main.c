#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

char convert_file_type(char file_type) {
       switch (file_type) {
                case 8:
                        return 'f';
                case 4:
                        return 'd';
       }
       return 'x';
}

int main() {
        DIR *dirStream;
        struct dirent *currentDirectoryItem;
        struct stat *currentFileStat;

        currentFileStat = malloc(sizeof(struct stat));


        int size = 256;
        char *buff = malloc(size);
        getcwd(buff, size);

        dirStream = opendir(buff);
        if (dirStream == NULL) {
                printf("Failed to open directory stream");
                return 1;
        }


        currentDirectoryItem = readdir(dirStream);

        while (currentDirectoryItem != NULL) {
                getcwd(buff, size);
                strcat(buff, "/");
                strcat(buff, currentDirectoryItem->d_name);
                stat(buff, currentFileStat);

                printf("%c %ld %s\n",
                                convert_file_type(currentDirectoryItem->d_type),
                                currentFileStat->st_size,
                                currentDirectoryItem->d_name);

                currentDirectoryItem = readdir(dirStream);
        }

        free(currentFileStat);
        free(dirStream);
        free(buff);
        return 0;
}
