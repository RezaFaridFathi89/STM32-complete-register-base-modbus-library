#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

int _close(int file) {
    return -1;
}

int _fstat(int file, struct stat *st) {
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int file) {
    return 1;
}

int _lseek(int file, int ptr, int dir) {
    return 0;
}

int _read(int file, char *ptr, int len) {
    errno = EBADF;
    return -1;
}

int _write(int file, char *ptr, int len) {
    return len;
}

int _kill(int pid, int sig) {
    return -1;
}

int _getpid(void) {
    return 1;
}
#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif
