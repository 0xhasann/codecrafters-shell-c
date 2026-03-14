#pragma once
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "util.h"

int jb_exit(char** args);
int jb_echo(char** args);
int jb_type(char** args);
int jb_builtin_count();
int jb_execute(char** args);
