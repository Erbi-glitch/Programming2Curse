#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>
#include <string.h>

char* formatdate(char* str, time_t val)
{
        strftime(str, 36, "%d.%m.%Y %H:%M:%S", localtime(&val));
        return str;
}

char* convert(int p, char* buf){

    if(buf==NULL){
        buf = malloc(10*sizeof(char));
    }

    char per[] = {'r', 'w', 'x'};
    int mask = 0400;
    for(int i =0; i<9;i++){
        if(p&mask){
            buf[i] = per[i%3];
        }
        else{
            buf[i] = '-';
        }
        mask >>= 1;
    }
    buf[9] = '\0';
    return buf;
}

// Пункт 3a
void list_files_no_recursion(const char *dir_path) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    char path[1024];
    struct stat st;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (lstat(path, &st) == -1) {
            perror("lstat");
            continue;
        }


        if (S_ISREG(st.st_mode)) {
            const char *ext = strrchr(entry->d_name, '.');
            if (ext && (strcmp(ext, ".c") == 0 || strcmp(ext, ".txt") == 0)) {
                if (st.st_size < 512) {
                    printf("%s\n", entry->d_name);
                }
            }
        }
    }
    closedir(dir);
}

// Пункт 3b
void list_files_recursive(const char *dir_path) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    char path[1024];
    struct stat st;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (lstat(path, &st) == -1) {
            perror("lstat");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            list_files_recursive(path);
        }

        if (S_ISREG(st.st_mode)) {
            const char *ext = strrchr(entry->d_name, '.');
            if (ext && (strcmp(ext, ".c") == 0 || strcmp(ext, ".txt") == 0)) {
                if (st.st_size < 512) {
                    printf("%s\n", path);
                }
            }
        }
    }
    closedir(dir);
}

int main(int argc, char* argv[]){
    printf("==== 1 ====\n");
    int p;
    char buf[10];
 char date[36];
    // printf("Enter p: ");
    // if(scanf("%o", &p) == 1){
    //     char* perm = convert(p, NULL);
    //     if (perm){
    //         printf("Prem: %s\n", perm);
    //         free(perm);
    //     }
    // }
    printf("==== 2 ====\n");

    DIR* dir = opendir(".");
    if(!dir){
        printf("22222\n");
        perror("opendir");
    }
    struct dirent* entry;
    struct stat st;
    while ( (entry = readdir(dir)) != NULL) {
        if(lstat(entry->d_name, &st)== -1){
            continue;
        }
        char* perms = convert(st.st_mode & 0777, buf);
        printf("%lu %s %ld %s %s\n",
            st.st_ino, perms, (long)st.st_mode, formatdate(date, st.st_atime), entry->d_name);
    };

    closedir(dir);

    // Пункт 3:
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory> [--recursive]\n", argv[0]);
        return 1;
    }

    printf("\n=== Filtered files ===\n");
    if (argc == 3 && strcmp(argv[2], "--recursive") == 0) {
        list_files_recursive(argv[1]);
    } else {
        list_files_no_recursion(argv[1]);
    }

    return 0;
}