#ifndef _TINY_CONTAINER_H_
#define _TINY_CONTAINER_H_


#include <sched.h> 
#include <sys/mount.h> 
#include <sys/syscall.h> 
#include <sys/wait.h> 
#include <sys/stat.h> 
#include <unistd.h>
#include <errno.h>
#include <cstring> 
#include <stdlib.h>
#include <iostream>


namespace has
{
  namespace tiny_container
   {
      void finish(const char* msg);
      void must_mkdir(const char* path, mode_t mode = 0755);
      void setup_rootfs(const char* newroot);
      void mount_proc();
      int child_main(void* arg);
  }
}
#endif
