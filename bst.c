//
// Created by gerstl on 12/18/2024.
//
#include <stdio.h>
#include "bst.h"
#include <stdlib.h>
#include <assert.h>
#include <pthread.h>


int memoryTestStudent() {
    // Students: Feel free to write your own test in this function
    // return 0 for success
    // return non-zero for failure
    bst b;
    return 0;
}

int bst_initialize(bst* tree) {
    /* FILL IN */
    if (tree == NULL) {
        return -1;
    }

    tree->root = NULL;

    if (pthread_mutex_init(&tree->root_lock, NULL) != 0) {
        return -1;
    }

    return 0;

}

/**
 * Insert into the tree
 * @param tree
 * @param value
 * @return 0 if successful, non-zero if the element already exists (returns the count)
 */
int bst_insert(bst* tree, int value) {
    /* FILL IN */
    if (tree == NULL) {
        return -1;
    }

    pthread_mutex_lock(&tree->root_lock);

    if (tree->root == NULL) {
        BSTNode* node = malloc(sizeof(BSTNode));

        if (node == NULL) {
            pthread_mutex_unlock(&tree->root_lock);
            return -1;
        }

        node->value = value;
        node->count = 1;
        node->left = NULL;
        node->right = NULL;

        if (pthread_mutex_init(&node->lock, NULL) != 0) {
            free(node);
            pthread_mutex_unlock(&tree->root_lock);
            return -1;
        }

        tree->root = node;
        pthread_mutex_unlock(&tree->root_lock);
        return 1;
    }

    BSTNode* current = tree->root;
    pthread_mutex_lock(&current->lock);
    pthread_mutex_unlock(&tree->root_lock);

    while (1) {
        if (value == current->value) {
            current->count++;
            int result = current->count;

            pthread_mutex_unlock(&current->lock);
            return result;
        }

        BSTNode** next;

        if (value < current->value) {
            next = &current->left;
        } else {
            next = &current->right;
        }

        if (*next == NULL) {
            BSTNode* node = malloc(sizeof(BSTNode));

            if (node == NULL) {
                pthread_mutex_unlock(&current->lock);
                return -1;
            }

            node->value = value;
            node->count = 1;
            node->left = NULL;
            node->right = NULL;

            if (pthread_mutex_init(&node->lock, NULL) != 0) {
                free(node);
                pthread_mutex_unlock(&current->lock);
                return -1;
            }

            *next = node;
            pthread_mutex_unlock(&current->lock);
            return 1;
        }

        BSTNode* child = *next;

        pthread_mutex_lock(&child->lock);
        pthread_mutex_unlock(&current->lock);

        current = child;
    }

}

/**
 * Remove
 * @param tree
 * @param value
 * @return the count of remaining items with value 'value'. If none are found (error) returns -1.
 */
int bst_remove(bst* tree, int value) {
    /* FILL IN */
    if (tree == NULL) {
        return 0;
    }

    BSTNode* current = tree->root;

    while (current != NULL) {
        if (value == current->value) {
            if (current->count == 0) {
                return 0;
            }

            current->count--;
            return current->count;
        }

        if (value < current->value) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;

}

/**
 * Find the item in the bst
 * @param tree
 * @param value
 * @return the count of the node, if it exists. If not, 0.
 */
int bst_search(const bst* tree, int value) {
    /* FILL IN */
    if (tree == NULL) {
        return 0;
    }

    BSTNode* current = tree->root;

    while (current != NULL) {
        if (value == current->value) {
            return current->count;
        }

        if (value < current->value) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;

}