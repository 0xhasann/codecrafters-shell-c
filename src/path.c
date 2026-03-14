#include "path.h"
#include <stdlib.h> // malloc, realloc
#include <string.h> // strncpy, strtok
#include <sys/stat.h>
#include <sys/types.h>
JB_Path* path = NULL;

JB_Path* load_path() {
    JB_Path* path = (JB_Path*) malloc(sizeof(JB_Path));
    if (!path) {
        fprintf(stderr, "Failed to malloc path\n"); 
        exit(1);
    }

    char* path_env = getenv("PATH");
    if (!path_env) {
        fprintf(stderr, "PATH variable not available\n"); 
        exit(1);
    }

    char** dirs = split(path_env, ":");  
    if (!dirs) {
        fprintf(stderr, "split failed\n"); 
        exit(1);
    }

    path->dirs = dirs;

    return path;
}

char* find_in_path(JB_Path* path, char* needle) {
    int i = 0;
    char* dir;
    struct dirent *dp;
    while ((dir = path->dirs[i++]) != NULL) {
      DIR *d = opendir(dir);
      if (d == NULL) {
        continue;
      }
        while ((dp = readdir(d)) != NULL) {
            //printf("DEBUG: dir: %s file: %s\n", dir, dp->d_name);
            if (strcmp(dp->d_name, needle) == 0) {
              // char* path = (char*) malloc((strlen(dir) + strlen(dp->d_name) +
              // 2) * sizeof(char)); strcat(path, dir); strcat(path, "/");
              // strcat(path, dp->d_name);
              // return path;
              char *full_path = (char *)malloc(
                  (strlen(dir) + strlen(dp->d_name) + 2) * sizeof(char));
              strcpy(full_path, dir);
              strcat(full_path, "/");
              strcat(full_path, dp->d_name);
              struct stat st;
              if (stat(full_path, &st) == 0 && (st.st_mode & 0111)) {
                closedir(d);
                return full_path;
              }
              free(full_path);
            }
        }
        closedir(d);
    }
    return NULL;
}
