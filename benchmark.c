#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include "benchmark.h"
#include "linked_list.h"
#include "bst_index.h"

// 1111 étudiants
#define DATA_SIZE 1111  

// Nombre de répétitions pour "fatiguer" le processeur
// Avec peu de données (1111), l'ordi est trop rapide. 
// On répète la recherche 200 000 fois pour voir les secondes défiler.
#define REPEAT_COUNT 200000 

void run_benchmark(ListNode** listHead, BSTNode** indexRoot) {
    printf("------> BENCHMARK : PERFORMANCE LISTE vs INDEX   \n");
    printf("Population : %d etudiants\n", DATA_SIZE);
    printf("Cible      : Recherche de l'ID 0 (Le plus ancien)\n");
    printf("Scenario   : PIRE CAS pour la liste (element en fin de chaine)\n");
    printf("Generation des donnees en cours...\n");

    // 1. Génération
    for (int i = 0; i < DATA_SIZE; i++) {
        Student s;
        s.id = i;
        sprintf(s.name, "Etudiant%d", i);
        sprintf(s.filliere, "Informatique");
        s.moyenne = 10.0 + (i % 10);

        // Insertion
        ListNode* node = add_student_to_list(listHead, s);
        *indexRoot = insert_into_index(*indexRoot, s.id, node);
    }
    printf("-> Base de donnees chargee.\n\n");
    
    // CIBLE : ID 0 (Le tout dernier élément de la liste chainée à cause de l'insertion en tête)
    int target_id = 0; 

    // TEST 1 : LISTE CHAINEE
    printf("[1] Lancement Recherche Sequentielle (Liste)...\n");
    printf("    (Repetition de la recherche %d fois pour mesurer le temps)\n", REPEAT_COUNT);
    
    clock_t start = clock(); // CHRONO START
    
    for(int k=0; k < REPEAT_COUNT; k++) {
        // Cette boucle force l'ordinateur à lire toute la liste 200 000 fois
        search_list_linear(*listHead, target_id);
    }
    
    clock_t end = clock(); // CHRONO STOP
    double time_list = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("    --> TEMPS FINAL : %.4f secondes\n", time_list);


    // TEST 2 : ARBRE BST 
    printf("\n[2] Lancement Recherche Indexee (BST)...\n");
    printf("    (Repetition de la recherche %d fois)\n", REPEAT_COUNT);
    
    start = clock(); // CHRONO START
    
    for(int k=0; k < REPEAT_COUNT; k++) {
        // Ici, on saute de branche en branche (beaucoup plus rapide)
        search_by_id(*indexRoot, target_id);
    }
    
    end = clock(); // stop chrono
    double time_bst = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("    --> TEMPS FINAL : %.4f secondes\n", time_bst);

    // --- VERDICT ---
    printf("\n============================================\n");
    printf("                 RESULTAT                    \n");
    printf("============================================\n");
    
    if (time_bst > 0.0001) { // pour ne pas diviser sur 0
        double ratio = time_list / time_bst;
        printf("Ton Index BST est %.1f fois plus rapide !\n", ratio);
        printf("Gain de performance : +%.0f%%\n", (ratio - 1)*100);
    } else {
        printf("Resultat : le BST est proche de 0s\n");
        printf("La difference est infinie en la comparant a la liste (%.4fs).\n", time_list);
    }
}