

/* GCC weak attribute definition */
#if defined (__GNUC__) && !defined (__clang__)
    #define __WEAK __attribute__((weak))
#else
    #define __WEAK __weak
#endif

/* GCC semihosting suppression & newlib-nano syscalls stubs */
#if defined (__GNUC__) && !defined (__clang__)
    /* Forward declaration */
    int __io_putchar(int ch);

    /* Disable semihosting for GCC */
    void _exit(int x) { while(1); }
    int _kill(int pid, int sig) { (void)pid; (void)sig; return -1; }
    int _getpid(void) { return 1; }
    /* newlib-nano syscalls stubs */
    int _close(int file) { (void)file; return -1; }
    int _fstat(int file, void *st) { (void)file; (void)st; return 0; }
    int _isatty(int file) { (void)file; return 1; }
    int _lseek(int file, int ptr, int dir) { (void)file; (void)ptr; (void)dir; return 0; }
    int _read(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; return 0; }
    int _write(int file, char *ptr, int len)
    {
        for (int i = 0; i < len; i++) {
            __io_putchar(ptr[i]);
        }
        return len;
    }
#endif

#if defined (__GNUC__) && !defined (__clang__)
    #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
    #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif


