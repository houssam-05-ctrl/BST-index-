#ifndef BST_INDEX_H
#define BST_INDEX_H
#include "models.h"

// Note : on passe le ListNode* (l'adresse dans la liste)
BSTNode* insert_into_index(BSTNode* root, int id, ListNode* ptrToList);
ListNode* search_by_id(BSTNode* root, int id);
void display_sorted_index(BSTNode* root);
void free_bst(BSTNode* root);

#endif