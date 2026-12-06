//
// Created by gerstl on 12/18/2024.
//

#include <stdio.h>
#include <limits.h>
#include <time.h>
#include <pthread.h>
#include <stdlib.h>
#include <assert.h>
#include "bst.h"
#include "bstTest.h"


struct memory_thread {
    bst*  tree;
    int* count_array;
    int rand_cap;
    int iteration_count;
};

void bst_printTree(bst* tree );

/* very basic test for you to get your code working */
int memoryTestZero() {
    bst test;
    // super basic to test your code.
    bst_initialize(&test);
    if (1 != bst_insert(&test, 50)) {
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_search(&test, 50)) {
        fprintf(stderr, "bst_search failed on line %d\n",__LINE__);
        return 1;
    }
    if (0 != bst_search(&test, 60)) {
        fprintf(stderr, "bst_search failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_insert(&test, 30)){
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_insert(&test, 70)){
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }

    bst_printTree(&test);
    /*
     *    (value:70,count:1)
     * (root](value:50,count:1)
     *    (value:30,count:1)
    */
    if (0 != bst_search(&test, 60)) {
        fprintf(stderr, "bst_search failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_insert(&test, 60)) {
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_search(&test, 60)) {
        fprintf(stderr, "bst_search failed on line %d\n",__LINE__);
        return 1;
    }
    if (2 !=  bst_insert(&test, 60)) {
         fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
         return 1;
     }
    if (2 != bst_search(&test, 60)) {
        fprintf(stderr, "bst_search failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_insert(&test, 12)) {
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }
    if (1 != bst_insert(&test, 399)){
        fprintf(stderr, "bst_insert failed on line %d\n",__LINE__);
        return 1;
    }
    checkBST(&test, 1);
    bst_printTree(&test);
    /*
    *          (value:399,count:1)
    *    (value:70,count:1)
    *          (value:60,count:2)
    * [root](value:50,count:1)
    *    (value:30,count:1)
            (value:12,count:1)
     */
    return 0;
}

#define LARGE_NUMBER 10000000
int memoryTestOne() {
    bst test;
    int i;
    int num;
    int operation;
    bst_initialize(&test);
    srand(time(NULL));
    for (i=0; i < LARGE_NUMBER; i++) {
        operation = rand() % 2;
        num = rand() % INT_MAX;
        if (0==operation) {
            bst_insert(&test, num);
        } else {
            bst_remove(&test, num);
        }
    }
    if (0 != checkBST(&test, 0)) {
        fprintf(stderr, "checkBST failed on line %d\n",__LINE__);
        return 1;
    }
    return 0;
}

void * memoryThread(void * mtv) {
    int i;
    int rand_num;
    struct memory_thread* mts = mtv;
    for (i=0; i < mts->iteration_count; i++) {
        rand_num = rand() % mts->rand_cap;
        mts->count_array[rand_num]++;
        bst_insert(mts->tree, rand_num);
    }
    return 0;
}

#define NUM_THREADS 10
#define RAND_CAP 200
#define ITERATION_COUNT 10000000
int memoryTestTwo() {
    bst tree;
    int result_code;
    int i;
    int j;
    int counters[RAND_CAP];
    pthread_t threads[NUM_THREADS];
    struct memory_thread thread_vars[NUM_THREADS];
    // initialize the tree
    bst_initialize(&tree);
    // create 10 insert arrays and initialize all
    for (i = 0; i < NUM_THREADS; i++) {
        /*    struct memory_thread {
            bst*  tree;
            int* count_array;
            int rand_cap;
            int iteration_count;
        };*/
        thread_vars[i].count_array = malloc(sizeof(int) * RAND_CAP);
        thread_vars[i].rand_cap = RAND_CAP;
        thread_vars[i].iteration_count = ITERATION_COUNT;
        thread_vars[i].tree = &tree;
        for (j=0; j<RAND_CAP; j++) {
           thread_vars[i].count_array[j] = 0;
        }
    }
    // Basic concurrent access
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, memoryThread, &thread_vars[i]);
    }
    // wait for the threads to complete
    for (i = 0; i < NUM_THREADS; i++) {
        result_code = pthread_join(threads[i], NULL);
        assert(!result_code);
        printf("In main: Thread %d has ended.\n", i);
    }
    // each thread has its own counters. Check in the end.
    for (i = 0; i < RAND_CAP; i++) {
        counters[i] = 0;
        for (j = 0; j < NUM_THREADS; j++) {
            counters[i] += thread_vars[j].count_array[i];
        }
    }
    // check for consistency
    for (i = 0; i < RAND_CAP; i++) {
        if (counters[i] != (j = bst_search(&tree, i))) {
            fprintf(stderr, "expected to find %d for index %d but found %d on line %d\n",
                counters[i],
                i,
                j,
                __LINE__);
            return 1;
        }
    }
    return 0;
}


int memoryTestThree() {
    bst test;
    // Basic concurrent access


    // Compare with the hashtable

    // check for consistency

    return 0;
}

int checkNode(BSTNode * node, int verbose, int min, int max) {
    if (0 == node) {
        return 0;
    }
    if (verbose) {
        fprintf(stdout, "checking that node %d is between %d and %d\n", node->value, min, max);
    }
    if (node->value < min || node->value > max) {
        fprintf(stderr, "node has value %d but should be between %d and %d\n",
            node->value, min, max);
        return 1;
    }
    /* Check whether the node makes sense*/
    if (0 != checkNode(node->left, verbose, min, node->value-1)) {
        return 1;
    }
    if (0 != checkNode(node->right, verbose, node->value+1, max)) {
        return 1;
    }
    return 0;
}
int checkBST(bst* tree, int verbose) {
    // traverse the tree. Make sure it makes sense (structure and order)
    if (0 == tree) {
        // empty tree is fine
        return 0;
    }
    if (0 != checkNode(tree->root, verbose, INT_MIN, INT_MAX)) {
        fprintf(stderr, "checkNode failed on line %d\n",__LINE__);
        return 1;
    }
    return 0;
}

void reverseInOrder(BSTNode * node, int indent) {
    int i;
    if (0 != node) {
        if (0 != node->right) {
            reverseInOrder(node->right, indent + 4);
        }
        for (i = 0; i < indent + 1; i++) {
            fprintf(stdout, " ");
        }
        if (0 == indent){
            fprintf(stdout, "[root]");
        }
        fprintf(stdout, "(value:%d,count:%d)\n", node->value, node->count);
        if (0 != node->left) {
            reverseInOrder(node->left, indent + 4);
        }
    }

}

void bst_printTree(bst* tree ) {
    fprintf(stdout, "\n");
    reverseInOrder(tree->root, 0);
    fflush(stdout);
}