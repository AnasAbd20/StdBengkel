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
        cout << node->nomorWO << ' ';
        inOrderWorkOrder(node->right);
    }
}

void preOrderWorkOrder(adrWorkOrder node){
    if(node != nullptr){
        cout << node->nomorWO << ' ';
        preOrderWorkOrder(node->left);
        preOrderWorkOrder(node->right);
    }
}

void postOrderWorkOrder(adrWorkOrder node){
    if(node != nullptr){
        postOrderWorkOrder(node->left);
        postOrderWorkOrder(node->right);
        cout << node->nomorWO << ' ';
    }
}

findMinWorkOrder() {
}
findMaxWorkOrder() {
}
heightBST() {
}
countBST() {
}
