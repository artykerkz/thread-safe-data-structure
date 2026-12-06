//
// Created by gerstl on 12/18/2024.
//

#ifndef BSTTEST_H
#define BSTTEST_H
#include "bst.h"
int memoryTestZero();
int memoryTestOne();
int memoryTestTwo();
int memoryTestThree();

/**
 * validates the tree looks correct. Note: This is written already in bstTest.c
 * @param tree
 * @return 0 if the BST makes sense, 1 otherwise
 */
int checkBST(bst* tree, int check);
#endif //BSTTEST_H
