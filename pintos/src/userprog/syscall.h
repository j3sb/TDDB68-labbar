#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H
#include "lib/kernel/list.h"
#include "threads/thread.h"

struct file_desc;

void syscall_init (void);

void ordered_insert(struct list *file_list, struct file_desc *input);
struct file_desc *get_file_desc(int fd);

int write (int fd, const void *buffer, unsigned size);
void halt(void);
bool create(const char *file, unsigned initial_size);
int open(const char *file);
void close(int fd);
int read(int fd, void *buffer, unsigned size);
void exit(int status);
int wait (tid_t pid);
tid_t exec (const char *cmd_line);
bool remove(const char *file_name);
int filesize(int fd);
int filesize(int fd);
unsigned tell(int fd);
void seek(int fd, unsigned position);


#endif /* userprog/syscall.h */
