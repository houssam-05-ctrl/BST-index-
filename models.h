#ifndef MODELS_H
#define MODELS_H

// payload de l etudiant 
typedef struct {
    int id;
    char name[50];
    char filliere[50];
    float moyenne;
} Student;

// node : pointage de la liste chainee ( index physique )
typedef struct ListNode {
    Student data;
    struct ListNode* next;
} ListNode;

// node : pointage de l arbre binaire de recherche ( index logique )
typedef struct BSTNode {
    int id_key;                 
    ListNode* listNodePtr;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

#endif