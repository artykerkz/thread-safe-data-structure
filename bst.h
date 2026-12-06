//
// Created by gerstl on 12/18/2024.
//

#ifndef BST_H
#define BST_H
#include <pthread.h>

typedef struct BSTNode_t {
    int value;
    int count;
    struct BSTNode_t* left;
    struct BSTNode_t* right;
    pthread_mutex_t lock;
} BSTNode;

typedef struct BST_Tree_t {
    BSTNode* root;
    pthread_mutex_t root_lock;
} bst;

/* Your test code */
int memoryTestStudent();
/* functions for the bst */
/**
 * Initialize the BST
 * @param tree
 * @return 0 if successful, non-zero for error
 */
int bst_initialize(bst* tree);

/**
 * Insert into the tree
 * @param tree
 * @param value
 * @return 0 if successful, non-zero if the element already exists (returns the count)
 */
int bst_insert(bst* tree, int value);

/**
 * Remove
 * @param tree
 * @param value
 * @return the count of remaining items with value 'value'. If none are found (error) returns 0.
 */
int bst_remove(bst* tree, int value);

/**
 * Find the item in the bst
 * @param tree
 * @param value
 * @return the count of the node, if it exists. If not, 0.
 */
int bst_search(const bst* tree, int value);

#endif //BST_H
