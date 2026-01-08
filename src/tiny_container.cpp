#include "../include/tiny_container.h"

namespace has {
namespace tiny_container {
void finish(const char* msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

void must_mkdir(const char* path, mode_t mode) {
  if (mkdir(path, mode) == -1 && errno != EEXIST)
    finish(path);
}

void setup_rootfs(const char* newroot) {
  // Make newroot a mount point
  if (mount(newroot, newroot, nullptr, MS_BIND | MS_REC, nullptr) == -1)
    finish("bind-mount newroot");

  // Create directory for old root
  std::string put_old = std::string(newroot) + "/oldroot";
  must_mkdir(put_old.c_str());

  // pivot_root(newroot, newroot/oldroot)
  if (syscall(SYS_pivot_root, newroot, put_old.c_str()) == -1)
    finish("pivot_root");

  // Change to new root
  if (chdir("/") == -1)
    finish("chdir /");

  // Unmount old root
  if (umount2("/oldroot", MNT_DETACH) == -1)
    finish("umount oldroot");

  rmdir("/oldroot");
}

void mount_proc() {
  must_mkdir("/proc");
  if (mount("proc", "/proc", "proc", 0, nullptr) == -1)
    finish("mount proc");
}

int child_main(void* arg) {
  const char* rootfs = (const char*)arg;

  // Set hostname
  sethostname("toy-container", 13);

  // Make mounts private
  if (mount(nullptr, "/", nullptr, MS_REC | MS_PRIVATE, nullptr) == -1)
    finish("mount private");

  // Setup root filesystem
  setup_rootfs(rootfs);

  // Mount /proc
  mount_proc();

  // Execute shell
  char* const args[] = {(char*)"/bin/sh", nullptr};
  execv("/bin/sh", args);

  finish("execv");
  return 0;
}

}  // namespace tiny_container
}  // namespace has
