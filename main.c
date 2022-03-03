#include "list.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

struct student {
	char *name;
	struct list_elem elem;
};


void insert (struct list *student_list) {
    char *name;
    name = (char*) malloc(MAX_STRING_LENGTH);
    printf("name of student: ");
    scanf("%s", name);
    printf("%s\n", name);
    
    struct student *this_dude = (struct student *)malloc(sizeof(struct student));
    this_dude->name = name;
    list_push_back(student_list, &(this_dude->elem));
}

void delete (struct list *student_list) {
    char *name;
    name = (char*) malloc(MAX_STRING_LENGTH);
    printf("name of student: ");
    scanf("%s", name);
    printf("%s\n", name);
    
    struct list_elem *node = list_begin(student_list);
    struct list_elem *end = list_end(student_list);
    
    struct student *stud = list_entry (node, struct student, elem);
    
    while(node != end){
        stud = list_entry (node, struct student, elem);
        printf("%s\n", stud->name);
        if(strcmp(stud->name, name) == 0){
            list_remove(node);
            freeStud(stud);
            free(name);
            printf("be gone\n");
            return;
        }
        node = list_next(&stud->elem);
    }
    free(name);
    printf("did not find student\n");
}

void freeStud(struct student *stud){
    free(stud->name);
    free(stud);
}

void list (struct list *student_list) {
    struct list_elem *node = list_begin(student_list);
    struct list_elem *end = list_end(student_list);
    
    struct student *stud;
    
    while(node != end){
        stud = list_entry (node, struct student, elem);
        printf("%s\n", stud->name);
        node = list_next(&stud->elem);
    }


    for (struct list_elem *node = list_begin (student_list); node != list_end (student_list); node = list_next (node))
    {
        stud = list_entry (node, struct student, elem);

        printf("new: %s\n", stud->name);
    }
}

void quit (struct list *student_list) {
    struct list_elem *node = list_begin(student_list);
    struct list_elem *end = list_end(student_list);
    
    struct list_elem *temp;
    
    struct student *stud;
    
    while(node != end){
        temp = list_next(node);
        stud = list_entry (node, struct student, elem);
        printf("%s\n", stud->name);
        
        freeStud(stud);
        
        node = temp;
    }
    
    exit(0);
}

int main() {
	struct list student_list;
	list_init (&student_list);
	int opt;

	do {
		printf("Menu:\n");
		printf("1 - Insert student\n");
		printf("2 - Delete student\n");
		printf("3 - List students\n");
		printf("4 - Exit\n");
		scanf("%d", &opt);
		switch (opt) {
			case 1:
				{
					insert(&student_list);
					break;
				}
			case 2:
				{
					delete(&student_list);
					break;
				}
			case 3:
				{
					list(&student_list);
					break;
				}

			case 4:
				{
					quit(&student_list);
					break;
				}
			default:
				{
					printf("Quit? (1/0):\n");
					scanf("%d", &opt);
					if (opt)
						quit(&student_list);
					break;
				}
		}
	} while(1);
		
	return 0;
}
