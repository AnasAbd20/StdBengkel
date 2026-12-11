#include "bst.h"
#include <iostream>
using namespace std;

adrWorkOrder allocateWorkOrder(int workOrderNumber, ServiceAddress service){
    if (service == nullptr) {
        return nullptr;
    }
    adrworkOrder node = new elmWorkOrder;
    node->workOrderNumber = workOrderNumber;
    node->service = service;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void deallocateWorkOrder(adrWorkOrder node){
    delete node;
}

//========================= Node Work Order ========================

bool insertNodeWorkOrder(adrWorkOrder &root, int workOrderNumber, ServiceAddress service){
    if (root == nullptr) {
        root = allocateWorkOrder(workOrderNumber, service);
        return true;
    } else if (workOrderNumber < root->workOrderNumber) {
        return insertNodeWorkOrder(root->left, workOrderNumber, service);
    } else if (workOrderNumber > root->workOrderNumber) {
        return insertNodeWorkOrder(root->right, workOrderNumber, service);
    }
    return false;
}

adrWorkOrder findNodeWorkOrder(int workOrderNumber, adrWorkOrder root){
    if (root == nullptr){
        return nullptr;
    }
    if (workOrderNumber < root->workOrderNumber){
        return findNodeWorkOrder(workOrderNumber, root->left);
    } else if (workOrderNumber > root->workOrderNumber){
        return findNodeWorkOrder(workOrderNumber, root->right);
    }
    return root;
}

adrWorkOrder deleteNodeWorkOrder(adrWorkOrder root, int workOrderNumber){
    if (root == nullptr){
        return nullptr;
    }
    if (workOrderNumber < root->workOrderNumber){
        root->left = deleteNodeWorkOrder(root->left, workOrderNumber);
        return root;
    }
    if (workOrderNumber > root->workOrderNumber){
        root->right = deleteNodeWorkOrder(root->right, workOrderNumber);
        return root;
    }
    if (root->left == nullptr) {
        adrWorkOrder child = root->right;
        deallocateWorkOrder(root);
        return child;
    }

    if (root->right == nullptr) {
        adrWorkOrder child = root->left;
        deallocateWorkOrder(root);
        return child;
    }


    // Ambil nomor dan alamat servis dari WO terkecil di subtree kanan
    adrWorkOrder successor = findMinWorkOrder(root->right);
    root->workOrderNumber = successor->workOrderNumber;
    root->service = successor->service;
    root->right = deleteNodeWorkOrder(root->right, successor->workOrderNumber);
    return root;
}

//========================= BSTWorkOrder ========================

void createBST(BSTWorkOrder &tree){
    tree.root = nullptr;
}

bool insertWorkOrder(BSTWorkOrder &tree, int workOrderNumber, ServiceAddress service) {
    return insertNodeWorkOrder(tree.root, workOrderNumber, service);
}

adrWorkOrder searchWorkOrder(BSTWorkOrder tree, int workOrderNumber) {
    return findNodeWorkOrder(workOrderNumber, tree.root);
}

bool deleteWorkOrder(BSTWorkOrder &tree, int workOrderNumber) {
    if (searchWorkOrder(tree, workOrderNumber) == nullptr) {
        return false;
    }

    tree.root = deleteNodeWorkOrder(tree.root, workOrderNumber);
    return true;
}

//========================= Traversal ========================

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

//========================= Func bantu ========================

adrWorkOrder findMinWorkOrder(adrWorkOrder node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}
adrWorkOrder findMaxWorkOrder(adrWorkOrder node) {
    while (node != nullptr && node->right != nullptr) {
        node = node->right;
    }
    return node;
}
int heightBST(adrWorkOrder node){
    if (node == nullptr) {
        return -1;
    }

    int tinggiKiri = heightBST(node->left);
    int tinggiKanan = heightBST(node->right);
    return 1 + (tinggiKiri > tinggiKanan ? tinggiKiri : tinggiKanan);
}
int countBST(adrWorkOrder node){
    if (node == nullptr) {
        return 0;
    }
    return 1 + countBST(node->left) + countBST(node->right);
}