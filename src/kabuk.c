#include "../include/kabuk.h"

#include <stdlib.h>
#include <string.h>

struct kabuk_t {
    size_t buffer_size;  // May be realloccated, do not rely on it.
    size_t arg_count;
    size_t arg_capacity;
    FILE* input;
    char* buffer;
    char** args;
};

kabuk_t* kabuk_init(FILE* fp) {
    kabuk_t* kp = (kabuk_t*)malloc(sizeof(kabuk_t));
    if (!kp) return NULL;
    
    kp->buffer_size = KABUK_BUFFER_SIZE;
    kp->arg_count = 0;
    kp->arg_capacity = KABUK_BUFFER_SIZE;
    kp->input = fp;
    kp->buffer = (char*)malloc(sizeof(char) * kp->buffer_size);
    if (!kp->buffer) {
        free(kp);
        return NULL;
    }
    kp->args = (char**)malloc(sizeof(char*) * kp->buffer_size);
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
    printf("> ");
    kabuk_read_line(kp);
    kabuk_parse_line(kp);
    return EXIT_SUCCESS;
}

static int kabuk_read_line(kabuk_t* kp) {
    // getline() reallocs the buffer when required
    // Therefore, do not rely on "kp->buffer_size"
    ssize_t n = getline(&(kp->buffer), &(kp->buffer_size), kp->input);
    // End of file error, or any error
    if (n < 0) {
        printf("Error occured reading input.");
        return EXIT_FAILURE;
    }
    return 1;
}

static int kabuk_parse_line(kabuk_t* kp) {
    char* token;
    char* save_location;
    kp->arg_count = 0;  // reset it back to 0

    token = strtok_r(kp->buffer, KABUK_TOKEN_DELIMITER, &save_location);
    
    while (token != NULL) {
        // Handle capacity
        if (kp->arg_count >= kp->arg_capacity) {
            // kp->buffer_size will be incorrect upon reallocation (see 'kabuk_read_line()' function).
            // Use and modify kp->arg_capacity to manage the capacity of kp->args.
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

    for (size_t i = 0; i < kp->arg_count; ++i) {
        printf("[TOKEN: %zu]: %s\n", i, kp->args[i]);
    }

    return EXIT_SUCCESS;
}