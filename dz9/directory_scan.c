#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <linux/limits.h> 

int is_executable_with_permissions(const char *filename, struct stat *st) {

    if (!S_ISREG(st->st_mode)) {
        return 0;
    }

    if ((st->st_mode & (S_IRUSR | S_IXUSR)) != (S_IRUSR | S_IXUSR)) {
        return 0;
    }
    if ((st->st_mode & (S_IRGRP | S_IXGRP)) != (S_IRGRP | S_IXGRP)) {
        return 0;
    }
    
    return 1;
}


void process_symlinks(const char *dirpath) {
    DIR *dir = opendir(dirpath);
    if (!dir) {
        perror("opendir");
        return;
    }
    
    struct dirent *entry;
    struct stat st;
    char fullpath[PATH_MAX];
    
    while ((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        

        snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
        

        if (lstat(fullpath, &st) == -1) {
            perror("lstat");
            continue;
        }
        

        if (S_ISLNK(st.st_mode)) {
            char link_target[PATH_MAX];
            ssize_t len = readlink(fullpath, link_target, sizeof(link_target) - 1);
            if (len != -1) {
                link_target[len] = '\0';
                printf("Символьная ссылка: %s -> %s\n", entry->d_name, link_target);
            } else {
                perror("readlink");
            }
        }
    }
    
    closedir(dir);
}


void traverse_directory(const char *dirpath) {
    DIR *dir = opendir(dirpath);
    if (!dir) {
        perror("opendir");
        return;
    }
    
    struct dirent *entry;
    struct stat st;
    char fullpath[PATH_MAX];
    
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        

        snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
        
        if (lstat(fullpath, &st) == -1) {
            perror("lstat");
            continue;
        }
        

        if (S_ISDIR(st.st_mode)) {
            traverse_directory(fullpath);
        }

        else if (is_executable_with_permissions(fullpath, &st)) {
            printf("Исполняемый файл: %s\n", fullpath);
        }
    }
    
    closedir(dir);
}

int main() {
    printf("=== Символьные ссылки в текущем каталоге ===\n");
    process_symlinks(".");
    
    printf("\n=== Исполняемые файлы во всех подкаталогах ===\n");
    traverse_directory(".");
    
    return 0;
}