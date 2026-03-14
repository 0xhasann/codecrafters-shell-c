#include "builtin.h"
#include "path.h"

static char* builtin_str[] = {
    "exit",
    "echo",
    "type"
};

static int (*builtin_func[]) (char**)= {
    &jb_exit,
    &jb_echo,
    &jb_type
};

int jb_exit(char** args) {
    exit(atoi(args[1]));    
}

int jb_echo(char** args) {
    int i = 1;
    while (args[i] != NULL) {
        printf("%s ", args[i++]);
    }
    printf("\n");
    return 0;
}

int jb_type(char** args) {
    for (int i = 0; i < jb_builtin_count(); i++) {
        if (strcmp(args[1], builtin_str[i]) == 0) {
            printf("%s is a shell builtin\n", args[1]);
            return 0;
        }
    }
    char* location;
    if ((location = find_in_path(path, args[1])) != NULL) {
        printf("%s is %s\n", args[1], location);
        return 0;
    }
    printf("%s: not found\n", args[1]);
    return 0;
}


int jb_builtin_count() {
    return sizeof(builtin_str) / sizeof(char*);
}
