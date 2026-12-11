// include/bst.h
#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mll.h"

typedef adrServis ServiceAddress;
typedef struct elmWorkOrder *adrWorkOrder;

struct elmWorkOrder {
    int workOrderNumber; //key, misal 101
    ServiceAddress service;
    adrWorkOrder left;
    adrWorkOrder right;
};

struct BSTWorkOrder {
    adrWorkOrder root;
};

adrWorkOrder allocateWorkOrder(int workOrderNumber, ServiceAddress service);
void deallocateWorkOrder(adrWorkOrder node);

bool insertNodeWorkOrder(adrWorkOrder &root, int workOrderNumber, ServiceAddress service);
adrWorkOrder findNodeWorkOrder(int workOrderNumber, adrWorkOrder root);
adrWorkOrder deleteNodeWorkOrder(adrWorkOrder root, int workOrderNumber);

void createBST(BSTWorkOrder &tree);
bool insertWorkOrder(BSTWorkOrder &tree, int workOrderNumber, ServiceAddress service);
adrWorkOrder searchWorkOrder(BSTWorkOrder tree, int workOrderNumber);
bool deleteWorkOrder(BSTWorkOrder &tree, int workOrderNumber);

void inOrderWorkOrder(adrWorkOrder node);
void preOrderWorkOrder(adrWorkOrder node);
void postOrderWorkOrder(adrWorkOrder node);

adrWorkOrder findMinWorkOrder(adrWorkOrder node);
adrWorkOrder findMaxWorkOrder(adrWorkOrder node);
int heightBST(adrWorkOrder node);
int countBST(adrWorkOrder node);

#endif // BST_H_INCLUDED