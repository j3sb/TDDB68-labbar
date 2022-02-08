#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H
#include "lib/kernel/list.h"

struct file_desc;

void syscall_init (void);

int write (int fd, const void *buffer, unsigned size);
void ordered_insert(struct list *file_list, struct file_desc *input);
struct file_desc *get_file_desc(int fd);

#endif /* userprog/syscall.h */
