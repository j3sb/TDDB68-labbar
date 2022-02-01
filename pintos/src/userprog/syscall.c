#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
static void syscall_handler(struct intr_frame *);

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
      struct file *opened_file = filesys_open (file_name);
      f->eax = inode_get_inumber(file_get_inode(opened_file));
      break;
    }

    case SYS_EXIT:
    {

      thread_exit();
      break;
    }

    case SYS_HALT:
    {
      // not a good implementation, should exit all user programs first
      power_off();
      break;
    }

    default:
      break;
  }
}

int write(int fd, const void *buffer, unsigned size)
{
  //printf("called write\n");
  if (fd == STDOUT_FILENO)
  {
    putbuf(buffer, size);
    return size;
  }
  return 0;
}