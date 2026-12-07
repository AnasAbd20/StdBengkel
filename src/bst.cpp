#include "bst.h"
#include <iostream>

using namespace std;

void createBST(BSTWorkOrder &tree){
    tree.root = nullptr;
}

void insertWorkOrder(){
}

void searchWorkOrder(){
}

void deleteWorkOrder(){
}

void inOrderWorkOrder(adrWorkOrder node){
    if(node != nullptr){
        inOrderWorkOrder(node->left);
        cout << node->workOrderNumber << ' ';
        inOrderWorkOrder(node->right);
    }
}

void preOrderWorkOrder(adrWorkOrder node){
    if(node != nullptr){
        cout << node->workOrderNumber << ' ';
        preOrderWorkOrder(node->left);
        preOrderWorkOrder(node->right);
    }
}

void postOrderWorkOrder(adrWorkOrder node){
    if(node != nullptr){
        postOrderWorkOrder(node->left);
        postOrderWorkOrder(node->right);
        cout << node->workOrderNumber << ' ';
    }
}


adrWorkOrder findMinWorkOrder() {
}
adrWorkOrder findMaxWorkOrder() {
}
int heightBST(adrWorkOrder node) {
    if (node == nullptr){
        return -1;
    }
    return 1 + max(heightBST(node->right),heightBST(node->left));
}
int countNodesBST(adrWorkOrder node) {
    if (node == nullptr){
        return 0;
    }
    return 1 + countNodesBST(node->left) + countNodesBST(node->right);
}

int countLeafBST(adrWorkOrder node){
    if (node == nullptr){
        return 0;
    }
    if (node->right == nullptr && node->left == nullptr){
        return 1;
    }else{
        return countLeafBST(node->right) + countLeafBST(node->left);
    }
}
