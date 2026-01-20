#ifndef LINKED_LIST_H
#define LINKED_LIST_H
#include "models.h"

// Retourne un pointeur vers le noeud créé pour l'utiliser dans le BST
ListNode* add_student_to_list(ListNode** head, Student s);
void display_list_insertion_order(ListNode* head);
void free_list(ListNode* head);

// declaration for le benchmarking 
ListNode* search_list_linear(ListNode* head, int id);

#endif