#include "../include/kabuk.h"

#include <stdlib.h>

struct kabuk_t {
    size_t buffer_size;
    FILE* input;
    char* buffer;
};

kabuk_t* kabuk_init(FILE* fp) {
    kabuk_t* kp = (kabuk_t*)malloc(sizeof(kabuk_t));
    if (!kp) return NULL;
    kp->buffer_size = KABUK_BUFFER_SIZE;
    kp->input = fp;
    kp->buffer = (char*)malloc(sizeof(char) * kp->buffer_size);
    if (!kp->buffer) {
        free(kp);
        return NULL;
    }
    return kp;
}

void kabuk_destroy(kabuk_t* kabuk) {
    free(kabuk->buffer);
    free(kabuk);
}

int kabuk_main_loop(kabuk_t* kp) {
    printf("> ");
    kabuk_read_line(kp);
}

static int kabuk_read_line(kabuk_t* kp) {
    getline(&(kp->buffer), &(kp->buffer_size), kp->input);
    printf("%s", kp->buffer);
    return 0;
}