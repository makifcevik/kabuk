#include "../include/kabuk.h"

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include <unistd.h>

#include <sys/wait.h>
#include <errno.h>

struct kabuk_t {
    size_t arg_count;
    size_t arg_capacity;
    size_t buffer_size;
    FILE* input;
    char* buffer;
    char** args;
    bool should_exit;
};

struct builtin {
    const char* name;
    int (*fn) (kabuk_t*);
};

static const struct builtin builtins[] = {
    {"help", &kabuk_help},
    {"cd", &kabuk_cd},
    {"exit", &kabuk_exit}
};
#define NUM_OF_BUILTINS (sizeof(builtins) / sizeof(builtins[0]))

kabuk_t* kabuk_init(FILE* fp) {
    kabuk_t* kp = (kabuk_t*)malloc(sizeof(kabuk_t));
    if (!kp) return NULL;
    
    kp->arg_count = 0;
    kp->arg_capacity = KABUK_BUFFER_SIZE;
    kp->buffer_size = KABUK_BUFFER_SIZE;
    kp->input = fp;
    kp->should_exit = false;

    kp->buffer = (char*)malloc(sizeof(char) * KABUK_BUFFER_SIZE);
    if (!kp->buffer) {
        free(kp);
        return NULL;
    }
    kp->args = (char**)malloc(sizeof(char*) * KABUK_BUFFER_SIZE);
    if (!kp->args) {
        free(kp->buffer);
        free(kp);
        return NULL;
    }
    
    return kp;
}

void kabuk_destroy(kabuk_t* kabuk) {
    free(kabuk->args);
    free(kabuk->buffer);
    free(kabuk);
}

int kabuk_main_loop(kabuk_t* kp) {
    while(!kp->should_exit) {
        printf("> ");
        fflush(stdout);

        // Stop when a reading error occurs
        if (kabuk_read_line(kp) == EXIT_FAILURE) break;

        // Skip the execution if parsing fails
        if (kabuk_parse_line(kp) == EXIT_FAILURE) continue;

        kabuk_execute(kp);
    }
    return EXIT_SUCCESS;
}

static int kabuk_read_line(kabuk_t* kp) {
    // Note: getline() function reallocates the buffer when required.
    ssize_t n = getline(&(kp->buffer), &(kp->buffer_size), kp->input);
    // End of file error, or any error
    if (n < 0) {
        if (feof(kp->input)) {
            printf("\n");
            return EXIT_FAILURE;
        }
        perror("getline");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

static int kabuk_parse_line(kabuk_t* kp) {
    char* token;
    char* save_location;
    kp->arg_count = 0;  // reset it back to 0

    token = strtok_r(kp->buffer, KABUK_TOKEN_DELIMITER, &save_location);
    
    while (token != NULL) {
        // Handle capacity
        // arg_count + 1 to reserve a slot for the trailing NULL
        if (kp->arg_count + 1 >= kp->arg_capacity) {
            kp->arg_capacity *= 2;
            kp->args = realloc(kp->args, sizeof(char*) * kp->arg_capacity);
            if (!kp->args) {
                printf("Error occured during reallocation\n");
                exit(EXIT_FAILURE);
            }
        }
        kp->args[kp->arg_count++] = token;
        token = strtok_r(NULL, KABUK_TOKEN_DELIMITER, &save_location);
    }
    // End it with NULL -> it is what execvp() expects in kabuk_launch_process()
    kp->args[kp->arg_count] = NULL;

    return EXIT_SUCCESS;
}

static int kabuk_execute(kabuk_t* kp) {
    if (kp->arg_count == 0) {
        return EXIT_SUCCESS;  // Empty line -> No operation
    }
    // Check if it is a shell builtin function
    for (size_t i = 0; i < NUM_OF_BUILTINS; ++i) {
        if (strcmp(kp->args[0], builtins[i].name) == 0) {
            return builtins[i].fn(kp);
        }
    }
    return kabuk_launch_process(kp);
}

static int kabuk_launch_process(kabuk_t* kp) {
    pid_t child = fork();

    if (child < 0) {
        perror("Error forking process");
        return EXIT_FAILURE;
    }

    if (child == 0) {
        // Child process
        execvp(kp->args[0], kp->args);

        // Only reaches here if exec fails:
        perror("execvp");
        _exit(EXIT_FAILURE);
    }

    // Parent process
    int status;
    pid_t r;

    for(;;) {
        r = waitpid(child, &status, 0);  // No WUNTRACTED: No job control *yet*

        if (r == -1) {
            // Retry on signal interrupt
            if (errno == EINTR) continue;

            perror("waitpid error");
            return EXIT_FAILURE;
        }

        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        }

        if (WIFSIGNALED(status)) {
            return WTERMSIG(status);
        }
    }
}

static int kabuk_help(kabuk_t* kp) {
    // TODO: Implement body.
    (void) kp;
    printf("help called.\n");
    return EXIT_SUCCESS;
}

static int kabuk_cd(kabuk_t* kp) {
    if (kp->args[1] == NULL) {
        fprintf(stderr, "[Kabuk Error]: Invalid argument. Kabuk expected an argument to 'cd'\n");
        return EXIT_FAILURE;
    }
    if (chdir(kp->args[1]) < 0) {
        perror("[Kabuk Error]");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

static int kabuk_exit(kabuk_t* kp) {
    kp->should_exit = true;
    return EXIT_SUCCESS;
}