#include "../include/tiny_container.h"

using namespace std;
using namespace has::tiny_container;

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <rootfs>\n";
    return 1;
  }

  const char* rootfs = argv[1];

  // Allocate stack for clone()
  const int STACK_SIZE = 1024 * 1024;
  void* stack = malloc(STACK_SIZE);
  if (!stack) {
    has::tiny_container::finish("malloc");
  }

  // Clone flags: new PID, mount, UTS namespaces
  int flags = CLONE_NEWPID | CLONE_NEWNS | CLONE_NEWUTS | SIGCHLD;

  pid_t pid = clone(has::tiny_container::child_main, (char*)stack + STACK_SIZE, flags, (void*)rootfs);
  if (pid == -1)
    has::tiny_container::finish("clone");

  waitpid(pid, nullptr, 0);
  return 0;
}
