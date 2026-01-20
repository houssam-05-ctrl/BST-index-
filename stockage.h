#ifndef STORAGE_H
#define STORAGE_H
#include "models.h"
#include "linked_list.h"
#include "bst_index.h"

void save_data(const char* filename, ListNode* head);
void load_data(const char* filename, ListNode** head, BSTNode** root);

#endif