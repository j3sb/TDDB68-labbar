#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char ** argv){
    printf("hello world\n");
    struct list_item root;
    root.value = -1;
    root.next = NULL;
    
    for(int i = 0; i < 10; i++){
        append(&root, i);
    }
    for(int i = 0; i < 10; i++){
        input_sorted(&root, i);
    }

    for(int i = 0; i < 10; i++){
        prepend(&root, i);
    }   
    print(&root);
    clear(&root);
    printf("---\n");
    print(&root);
    
}

void append(struct list_item *first, int x){
    struct list_item *node = first;
    while(node->next != NULL){
        node = node->next;
    }
    node->next = malloc(sizeof(struct list_item));
    node->next->value = x;
    node->next->next = NULL;
}

void prepend(struct list_item *first, int x){
    struct list_item *nextnext = first->next;
    first->next = malloc(sizeof(struct list_item));
    first->next->value = x;
    first->next->next = nextnext;
}

void print(struct list_item *first){
    struct list_item *node = first;
    while(node->next != NULL){
        node = node->next;
        printf("%d, \n", node->value);
    }
}

void input_sorted(struct list_item *first, int x){
    struct list_item *node = first;
    
    while(node->next != NULL && node->next->value <= x){
        node = node->next;
    }
    struct list_item *nextnext = node->next;
    node->next = malloc(sizeof(struct list_item));
    node->next->value = x;
    node->next->next = nextnext;
    
}

void clear(struct list_item *first){
    struct list_item *node = first->next;
    struct list_item *next_node;
    while(node != NULL){
        next_node = node->next;
        free(node);
        node = next_node;
    }
    first->next = NULL;
}
