#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include "mll.h"

typedef struct elmWorkOrder *adrWorkOrder;

struct elmWorkOrder{
    int nomorWO;
    adrServis servis; //mll.h
    adrWorkOrder left;
    adrWorkOrder right;
};

struct BSTWorkOrder{
    adrWorkOrder root;
};


void createBST(BSTWorkOrder &tree);
void insertWorkOrder();
void searchWorkOrder();
void deleteWorkOrder();
void inOrderWorkOrder(adrWorkOrder node);
void preOrderWorkOrder(adrWorkOrder node);
void postOrderWorkOrder(adrWorkOrder node);
findMinWorkOrder();
findMaxWorkOrder();
heightBST();
countBST();

#endif // BST_H_INCLUDED
