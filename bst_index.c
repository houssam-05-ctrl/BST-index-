#include <stdio.h>
#include <stdlib.h>
#include "bst_index.h"

BSTNode* create_bst_node(int id, ListNode* ptrToList) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    if (!node) return NULL;
    node->id_key = id;
    node->listNodePtr = ptrToList; 
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode* insert_into_index(BSTNode* root, int id, ListNode* ptrToList) {
    if (root == NULL) {
        return create_bst_node(id, ptrToList);
    }
    
    if (id < root->id_key) {
        root->left = insert_into_index(root->left, id, ptrToList);
    } else if (id > root->id_key) {
        root->right = insert_into_index(root->right, id, ptrToList);
    }
    // Si id == root->id_key, pad de doublon => on ne fait rien
    return root;
}

ListNode* search_by_id(BSTNode* root, int id) {
    if (root == NULL) return NULL;
    
    if (id == root->id_key) {
        // on la trouve et on le retourne ( le ptr ) 
        return root->listNodePtr;
    }
    
    if (id < root->id_key) return search_by_id(root->left, id);
    return search_by_id(root->right, id);
}

// in-order
void display_sorted_index(BSTNode* root) {
    if (root != NULL) {
        display_sorted_index(root->left);
        
        Student s = root->listNodePtr->data; 
        printf("[ID: %d] %s | %s | Moy: %.2f\n", 
               s.id, s.name, s.filliere, s.moyenne);
        
        display_sorted_index(root->right);
    }
}

void free_bst(BSTNode* root) {
    if (root != NULL) {
        free_bst(root->left);
        free_bst(root->right);
        free(root); 
    }
}