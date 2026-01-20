// linked_list.c
#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

ListNode* add_student_to_list(ListNode** head, Student s) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    if (!newNode) {
        printf("allocation failed\n");
        return NULL;
    }
    newNode->data = s;
    
    // Insertion en tête (O(1)) - le plus rapide
    newNode->next = *head;
    *head = newNode;
    
    // On retourne l'adresse du noeud pour l'indexation
    return newNode; 
}

void display_list_insertion_order(ListNode* head) {
    printf("\nListe Complete\n");
    ListNode* current = head;
    while (current != NULL) {
        printf("[ID: %d] %s | %s | Moy: %.2f\n", 
               current->data.id, current->data.name, 
               current->data.filliere, current->data.moyenne);
        current = current->next;
    }
}

void free_list(ListNode* head) {
    ListNode* tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}