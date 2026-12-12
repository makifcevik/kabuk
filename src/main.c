#include "../include/kabuk.h"

int main(int argc, char **argv) {
    kabuk_t* kp = kabuk_init(stdin);
    kabuk_main_loop(kp);
    kabuk_destroy(kp);
    return 0;
}