#include <stdio.h>
#include <string.h>
#include "stockage.h"

void save_data(const char* filename, ListNode* head) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    ListNode* current = head;
    while (current != NULL) {
        fprintf(f, "%d;%s;%s;%.2f\n", 
                current->data.id, 
                current->data.name, 
                current->data.filliere, 
                current->data.moyenne);
        current = current->next;
    }
    fclose(f);
    printf("Donnees sauvegardees dans %s\n", filename);
}

void load_data(const char* filename, ListNode** head, BSTNode** root) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Fichier introuvable. Demarrage a vide.\n");
        return;
    }
    
    Student temp;
    // reset 
    *head = NULL; 
    *root = NULL;

    // reading the file line by line
    // Format attendu: %d;%[^;];%[^;];%f
    // %[^;] hada regex rh m3rof f linux ...
    while (fscanf(f, "%d;%49[^;];%49[^;];%f\n", 
                  &temp.id, temp.name, temp.filliere, &temp.moyenne) == 4) {
        
        // 1. Ajouter à la liste
        ListNode* newNodePtr = add_student_to_list(head, temp);
        
        // 2. Ajouter à l'index (BST) en utilisant le pointeur retourné
        *root = insert_into_index(*root, temp.id, newNodePtr);
    }
    
    fclose(f);
    printf("done\n");
}