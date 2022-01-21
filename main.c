#include "list.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
	char *name;
	struct list_elem elem;
};


void insert (struct list *student_list) {
    char *name;
    name = (char*) malloc(100);
    printf("name of student: ");
    scanf("%s", name);
    printf("%s\n", name);
    
    struct student *this_dude = (struct student *)malloc(sizeof(struct student));
    //this_dude->name = malloc(sizeof(name));
    this_dude->name = name;
    list_push_back(student_list, &(this_dude->elem));
}

void delete (struct list *student_list) {
}

void list (struct list *student_list) {
    struct list_elem *node = list_begin(student_list);
    struct list_elem *end = list_end(student_list);
    
    while(node != end){
        struct student *stud = list_entry (node, struct student, elem);
        printf("%s\n", stud->name);
        node = list_next(&stud->elem);
    }
}

void quit (struct list *student_list) {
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
