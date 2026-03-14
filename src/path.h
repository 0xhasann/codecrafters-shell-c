#pragma once
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "util.h"

typedef struct {
    char** dirs; 
} JB_Path;

JB_Path* load_path();
char* find_in_path(JB_Path* path, char* needle);

extern JB_Path* path;
