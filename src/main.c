#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include "../tests/tests.h"

void print_usage(){
    printf("Unknown or missing arguments\n");
}

int main(int argc, char *argv[]){
    struct option longopts[] = {
        {"test", optional_argument, NULL, 't'},
        {0, 0, 0, 0}
    };


    for (;;){
        int opt = getopt_long(argc, argv, "t", longopts, NULL);
        if (opt == -1) break;
        switch (opt){
            case 't':
                test();
                return 0;
            default:
                print_usage();
                break;
        }
    }
    print_usage();
    return 0;
}