#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "devices/input.h"
#include "filesys/file.h"
#include "filesys/filesys.h"
#include "threads/init.h"
#include <stdlib.h>
#include <stdlib.h>
#include <stdlib.h>

static void syscall_handler(struct intr_frame *);

struct file_desc{
  struct file * fp;
  int fd;
  struct list_elem elem;
};

void syscall_init(void)
{
  intr_register_int(0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void
syscall_handler(struct intr_frame *f UNUSED)
{
  //printf("system call!!!!\n");

  int syscall_nr = *(int *)f->esp;
  switch (syscall_nr)
  {
    case SYS_WRITE:
    {
      //printf("writing\n");
      int fd = * (int *) (f->esp+4);
      const void *buf = * (void **) (f->esp+8);
      unsigned size = * (unsigned *) (f->esp+12);

      f->eax = write(fd, buf, size);
      break;
    }

    case SYS_CREATE:
    {
      char* file_name = * (char **) (f->esp+4);
      unsigned size = * (unsigned *) (f->esp+8);
      f->eax = filesys_create (file_name, size);
      break;
    }

    case SYS_OPEN:
    {
      char* file_name = * (char **) (f->esp+4);
      struct file *opened_file = (struct file *) filesys_open (file_name);
      if(opened_file == NULL){
        f->eax = -1;
        break;
      }
      struct file_desc *fds = (struct file_desc *) malloc(sizeof(struct file_desc));
      fds->fp = opened_file;
      ordered_insert(&thread_current()->opened_file_list, fds);
      //printf("created fd: %d\n", fds->fd);
      f->eax = fds->fd;
      break;
    }

    case SYS_CLOSE:
    {
      int fd = * (int *) (f->esp + 4);

      //printf("closing fd: %d\n", fd);

      struct file_desc *fds = get_file_desc(fd);
      
      file_close(fds->fp);
      list_remove(&fds->elem);
      free(fds);


      break;
    }

    case SYS_READ:
    {
      int fd = * (int *) (f->esp + 4);
      void *buffer = * (void **) (f->esp + 8);
      unsigned size = * (unsigned *) (f->esp+12);

      // std input
      if(fd == STDIN_FILENO){
        int read_size = 0;
        while(read_size < size){
          * (char *)(buffer + read_size) = input_getc();
          read_size++;
        }
          f->eax = read_size;
          break;
      }

      struct file_desc *fds = get_file_desc(fd);
      
      if(fds == NULL){
        f->eax = -1;
        break;
      }

      f->eax = file_read(fds->fp, buffer, size);
      break;
    }

    case SYS_EXEC:
    {
      char* cmd_line = * (char **) (f->esp+4);
      // printf("executing %s", cmd_line);


      tid_t tid = process_execute(cmd_line);

      f->eax = tid;
      break;
    }

    case SYS_EXIT:
    {
      // printf("exiting\n");
      int exit_status = * (int *) (f->esp + 4);

      struct thread *cur = thread_current();

      cur->parent_relation->exit_status = exit_status;

      if(cur->parent->waiting_tid == cur->tid){
        sema_up(&cur->parent->parent_waiting);
      }

      printf("%s: exit(%d)\n", cur->name, exit_status);

      thread_exit();
      break;
    }

    case SYS_WAIT:
    {
      tid_t pid = * (tid_t *) (f->esp + 4);

      f->eax = process_wait(pid);
      break;
    }

    case SYS_HALT:
    {
      // not a good implementation, should exit all user programs first
      power_off();
      break;
    }

    default:
      printf("not implemented interupt");
      break;
  }
}

struct file_desc *get_file_desc(int fd){
  struct list *file_list = &thread_current()->opened_file_list;
  struct list_elem *node = list_begin(file_list);
  struct list_elem *end = list_end(file_list);
  
  struct file_desc *fds = list_entry (node, struct file_desc, elem);
  while(fds->fd != fd && node != end){
    node = node->next;
    fds = list_entry (node, struct file_desc, elem);
  }

  if(node == end){
    return NULL;
  }
  
  return fds;
}

void ordered_insert(struct list *file_list, struct file_desc *input){
  struct list_elem *node = list_begin(file_list);
  struct list_elem *end = list_end(file_list);
  
  struct file_desc *fds = list_entry (node, struct file_desc, elem);
  int i = 2;
  while(fds->fd == i && node != end){
    i++;
    node = node->next;
    fds = list_entry (node, struct file_desc, elem);
  }

  input->fd = i;
  list_insert(node, &input->elem);
}

int write(int fd, const void *buffer, unsigned size)
{
  //printf("called write\n");
  if (fd == STDOUT_FILENO)
  {
    putbuf(buffer, size);
    return size;
  }
  struct file* file = get_file_desc(fd)->fp;
  if(!file){
    return -1;
  }
  return file_write(file, buffer, size);
}