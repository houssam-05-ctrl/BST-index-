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
    
    // en tete O(1) : la plus rapide 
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
// pour benchmarking 
ListNode* search_list_linear(ListNode* head, int id) {
    ListNode* current = head;
    while (current != NULL) {
        if (current->data.id == id) {
            return current; // Trouvé !
        }
        current = current->next;
    }
    return NULL; // Pas trouvé
}