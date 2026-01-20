#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "models.h"
#include "linked_list.h"
#include "bst_index.h"
#include "stockage.h"

// Helper pour lire proprement une chaine
void read_string(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

int main() {
    ListNode* listHead = NULL;
    BSTNode* indexRoot = NULL;
    
    int choice;
    char filename[] = "database.txt";

    // Chargement automatique au démarrage
    load_data(filename, &listHead, &indexRoot);

    do {
        printf("\nCHOISISSEZ POUR FAIRE LA GESTION DES ETUDIANTS \n");
        printf("1. Ajouter un etudiant\n");
        printf("2. Rechercher par ID (via Index)\n");
        printf("3. Afficher tout (Ordre insertion - via Liste)\n");
        printf("4. Afficher trie par ID (via Index)\n");
        printf("5. Sauvegarder et Quitter\n");
        printf("Choix: ");
        scanf("%d", &choice);
        getchar(); // getter pour la chaine de char 

        if (choice == 1) {
            Student s;
            printf("ID: "); scanf("%d", &s.id); getchar();
            if (search_by_id(indexRoot, s.id) != NULL) {
                printf("Erreur: ID %d existe deja!\n", s.id);
                continue;
            }

            printf("Nom: "); read_string(s.name, 50);
            printf("Filiere: "); read_string(s.filliere, 50);
            printf("Moyenne: "); scanf("%f", &s.moyenne);

            // stockage phy
            ListNode* nodePtr = add_student_to_list(&listHead, s);
            
            // index logique
            indexRoot = insert_into_index(indexRoot, s.id, nodePtr);
            
            printf("Etudiant ajoute et indexe.\n");

        } else if (choice == 2) {
            int searchId;
            printf("Entrez ID a chercher: ");
            scanf("%d", &searchId);
            
            // recherche par bst ( o(logn))
            ListNode* result = search_by_id(indexRoot, searchId);
            
            if (result != NULL) {
                // ptr directe vers la liste 
                printf("TROUVE -> Nom: %s, Filliere: %s, Moy: %.2f\n", 
                       result->data.name, result->data.filliere, result->data.moyenne);
            } else {
                printf("Etudiant introuvable.\n");
            }

        } else if (choice == 3) {
            display_list_insertion_order(listHead);
        } else if (choice == 4) {
            printf("\nListe Triee par ID (via Index BST)\n");
            display_sorted_index(indexRoot);
        } else if (choice == 5) {
            save_data(filename, listHead);
            // Nettoyage mémoire
            free_list(listHead);
            free_bst(indexRoot);
            printf("Au revoir!\n");
        }

    } while (choice != 5);

    return 0;
}