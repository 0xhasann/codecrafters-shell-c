#include "util.h"
#include <stdlib.h>  // malloc, realloc
#include <string.h>  // strncpy, strtok

char* substr(char* input, int start, int end) {
    char* sub = (char*) malloc((end-start+1)*sizeof(char));
    strncpy(sub, input + start, end - start);
    sub[end-start] = '\0';
    return sub;
}

char** split(char* input, char* delim) {
    int bufsize = 64;
    int position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char* token;

    if (!tokens) {
        return NULL;
    }

    token = strtok(input, delim);
    while (token != NULL) {
        tokens[position++] = token;
        if (position >= bufsize) {
            bufsize += 64;
            tokens = realloc(tokens, bufsize * sizeof(char*));
            if (!tokens) {
                return NULL;
            }
        }
        token = strtok(NULL, delim);
    }
    tokens[position] = NULL;
    return tokens;
}
