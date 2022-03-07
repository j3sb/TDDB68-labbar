#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "devices/input.h"
#include "filesys/file.h"
#include "filesys/filesys.h"
#include "threads/init.h"
#include "threads/vaddr.h"
#include <stdlib.h>

static void syscall_handler(struct intr_frame *);

void syscall_init(void)
{
  intr_register_int(0x30, 3, INTR_ON, syscall_handler, "syscall");
}

void check_pointer(void *ptr){
  // printf("printing pointer\n");
  // printf("checking %p\n", ptr);
  if(ptr == NULL || ptr >= PHYS_BASE || pagedir_get_page(thread_current()->pagedir, ptr) == NULL){
    exit(-1);
  }
}

void check_string(char *str){
  check_pointer(str);
  while (*str != '\0'){
    check_pointer(str);
    str++;
  }
}

void check_buffer(void *buf, int size){
  check_pointer(buf);
  int i = 0;
  while (i < size){
    check_pointer(buf);
    buf++;
    i++;
  }
}

static void
syscall_handler(struct intr_frame *f)
{
  // printf("system call!!!! %p, should be less than %x\n", (int *)f->esp, PHYS_BASE);

  check_pointer(f->esp);

  int syscall_nr = *(int *)f->esp;
  switch (syscall_nr)
  {
    case SYS_WRITE:
    {
      // printf("writing\n");
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp+4);

      check_pointer(f->esp+8);
      const void *buf = * (void **) (f->esp+8);

      check_pointer(f->esp+12);
      unsigned size = * (unsigned *) (f->esp+12);

      f->eax = write(fd, buf, size);
      // printf("writing end\n");
      break;
    }

    case SYS_CREATE:
    {
      // printf("creating\n");
      check_pointer(f->esp+4);
      char* file_name = * (char **) (f->esp+4);
      check_pointer(f->esp+8);
      unsigned size = * (unsigned *) (f->esp+8);

      f->eax = create(file_name, size);
      // printf("creating end\n");
      break;
    }

    case SYS_OPEN:
    {
      // printf("opening\n");
      check_pointer(f->esp+4);
      char* file_name = * (char **) (f->esp+4);
      
      f->eax = open(file_name);
      // printf("opening end\n");
      break;
    }

    case SYS_CLOSE:
    {
      // printf("closing\n");
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp + 4);

      close(fd);
      // printf("closing end\n");
      break;
    }

    case SYS_READ:
    {
      // printf("reading\n");
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp + 4);
      check_pointer(f->esp+8);
      void *buffer = * (void **) (f->esp + 8);
      check_pointer(f->esp+12);
      unsigned size = * (unsigned *) (f->esp+12);

      f->eax = read(fd, buffer, size);
      // printf("reading end, read %d bytes\n", f->eax);
      break;
    }

    case SYS_EXEC:
    {
      check_pointer(f->esp+4);
      char* cmd_line = * (char **) (f->esp+4);

      f->eax = exec(cmd_line);
      break;
    }

    case SYS_EXIT:
    {
      check_pointer(f->esp+4);
      int exit_status = * (int *) (f->esp + 4);

      exit(exit_status);
      break;
    }

    case SYS_WAIT:
    {
      check_pointer(f->esp+4);
      tid_t pid = * (tid_t *) (f->esp + 4);

      f->eax = wait(pid);
      break;
    }

    case SYS_REMOVE:
    {
      // printf("removing\n");
      check_pointer(f->esp+4);
      char* file_name = * (char **) (f->esp+4);

      f->eax = remove(file_name);
      // printf("removing end\n");
      break;
    }

    case SYS_SEEK:
    {
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp + 4);
      check_pointer(f->esp+8);
      unsigned pos = * (unsigned *) (f->esp+8);

      seek(fd, pos);
      break;
    }

    case SYS_TELL:
    {
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp + 4);

      f->eax = tell(fd);
      break;
    }

    case SYS_FILESIZE:
    {
      check_pointer(f->esp+4);
      int fd = * (int *) (f->esp + 4);

      f->eax = filesize(fd);
      break;
    }

    case SYS_HALT:
    {
      halt();
      break;
    }

    default:
      printf("not implemented interupt you noob\n");
      break;
  }
}

tid_t exec (const char *cmd_line){
  check_string(cmd_line);
  return process_execute(cmd_line);
}

int wait (tid_t pid){
  // printf("waiting for: %d\n", pid);
  return process_wait(pid);
}

struct file_desc *get_file_desc(int fd){
  struct list *list = &thread_current()->opened_file_list;
  struct list_elem *node;
  
  struct file_desc *fds;
  // while(fds->fd != fd && node != end){
  //   node = node->next;
  //   fds = list_entry (node, struct file_desc, elem);
  // }

  for (node = list_begin (list); node != list_end (list); node = list_next (node))
  {
    fds = list_entry (node, struct file_desc, elem);

    if(fds->fd == fd){
      break;
    }
  }
 

  if(node == list_end (list)){
    // printf("fd is nowhere to be seen\n");
    return NULL;
  }
  
  // printf("found fd\n");
  return fds;
}

void ordered_insert(struct list *list, struct file_desc *input){
  struct list_elem *node;
  
  struct file_desc *fds;
  int i = 2;
  // while(fds->fd == i && node != end){
  //   i++;
  //   node = node->next;
  //   fds = list_entry (node, struct file_desc, elem);
  // }

  for (node = list_begin (list); fds->fd == i, node != list_end (list); node = list_next (node))
  {
    fds = list_entry (node, struct file_desc, elem);
    i++;
    // printf("fd: %d, i: %d\n", fds->fd, i);
    if(fds->fd != i){
      break;
    }
  }

  input->fd = i;
  list_insert(node, &input->elem);
}

int write(int fd, const void *buffer, unsigned size)
{
  check_buffer(buffer, size);
  // printf("writing\n");
  if (fd == STDOUT_FILENO)
  {
    putbuf(buffer, size);
    return size;
  }

  struct file_desc* file = get_file_desc(fd);

  if(file == NULL){
    return -1;
  }

  return file_write(file->fp, buffer, size);
}

void halt(void){
  power_off();
}

bool create(const char *file, unsigned initial_size){
  check_string(file);
  return filesys_create (file, initial_size);
}

int open(const char *file){
  check_string(file);

  // printf("opening %s\n", file);

  struct file *opened_file = (struct file *) filesys_open (file);
  // printf("opened %p\n", opened_file);
  if(opened_file == NULL){
    // printf("file doesn't exist\n");
    return -1;
  }
  struct file_desc *fds = (struct file_desc *) malloc(sizeof(struct file_desc));
  fds->fp = opened_file;
  // printf("inserting file in file_list\n");
  ordered_insert(&thread_current()->opened_file_list, fds);
  // printf("created fd: %d\n", fds->fd);
  return fds->fd;
}

void close(int fd){
  // printf("closing fd: %d\n", fd);

  struct file_desc *fds = get_file_desc(fd);
  
  if(fds == NULL){
    return;
  }

  file_close(fds->fp);
  list_remove(&fds->elem);
  free(fds);
}


int read(int fd, void *buffer, unsigned size){
  check_buffer(buffer, size);

  // printf("reading fd: %d, STDIN_FILENO: %d\n", fd, STDIN_FILENO);

  // std input
  if(fd == STDIN_FILENO){
    int read_size = 0;
    while(read_size < size){
      * (char *)(buffer + read_size) = input_getc();
      read_size++;
    }
      return read_size;
  }

  struct file_desc *fds = get_file_desc(fd);
  
  // printf("fds: %p\n", fds);

  if(fds == NULL){
    // printf("is null\n");
    return -1;
  }
  return file_read(fds->fp, buffer, size);
}


void exit(int status){
  // printf("exiting\n");
  struct thread *cur = thread_current();

  cur->parent_relation->exit_status = status;

  if(cur->parent->waiting_tid == cur->tid){
    // printf("sema upping my poor parent, tid: %d\n", cur->tid);
    sema_up(&cur->parent->parent_waiting);
  }

  // printf("tid: %d\n", cur->tid);
  printf("%s: exit(%d)\n", cur->name, status);

  thread_exit();
}

void seek(int fd, unsigned position){
  struct file_desc *descriptor = get_file_desc(fd);
  if(descriptor == NULL)
    return;

  file_seek(descriptor->fp, position);
}

unsigned tell(int fd){
  struct file_desc *descriptor = get_file_desc(fd);
  if(descriptor == NULL)
    return -1;

  return file_tell(descriptor->fp);
}

int filesize(int fd){
  struct file_desc *descriptor = get_file_desc(fd);
  if(descriptor == NULL)
    return -1;

  return file_length(descriptor->fp);
}

bool remove(const char *file_name){
  check_string(file_name);

  return filesys_remove(file_name);
}