#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "bstTest.h"
#include "BST.h"

int main(int argc, char** argv) {
    setlocale(LC_NUMERIC,"");
    int return_value = EXIT_SUCCESS;

    if (0 != memoryTestZero()) {
        fprintf(stderr,"Failure in BST test zero");
        return_value = EXIT_FAILURE;
    }
    if (0 != memoryTestOne()) {
        fprintf(stderr,"Failure in BST test one");
        return_value = EXIT_FAILURE;
    }
    if (0 != memoryTestTwo()) {
        fprintf(stderr,"Failure in BST test two");
        return_value = EXIT_FAILURE;
    }
    if (0 != memoryTestThree()) {
        fprintf(stderr,"Failure in BST test three");
        return_value = EXIT_FAILURE;
    }
    if (EXIT_SUCCESS==return_value) {
        fprintf(stdout,"Tests Succeeded");
    }
    fflush(stdout);
    fflush(stderr);
    return (return_value);
}

