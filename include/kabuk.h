#define _POSIX_C_SOURCE 200809L
#define KABUK_BUFFER_SIZE 1024
#define KABUK_TOKEN_DELIMITER " \n\r\t"

#include <stdio.h>

// incomplete/opaque type (private, encapsulated)
typedef struct kabuk_t kabuk_t;

kabuk_t* kabuk_init(FILE*);
void kabuk_destroy(kabuk_t*);

int kabuk_main_loop(kabuk_t*);

static int kabuk_read_line(kabuk_t*);
static int kabuk_parse_line(kabuk_t*);
static int kabuk_execute(kabuk_t*);
static int kabuk_launch_process(kabuk_t*);

// Shell Built-in functions
static int kabuk_help(char** args);
static int kabuk_cd(char** args);
static int kabuk_exit(char** args);