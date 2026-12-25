#include <cstdio>
#include <cstdlib>
#include <execinfo.h>

// link.py routes every function the harness does not have yet to this one.
extern "C" [[noreturn]] void harness_missing(const char* name) {
    std::fflush(stdout);
    std::fprintf(stderr, "harness: missing function %s\n", name);
    void* frames[40];
    backtrace_symbols_fd(frames, backtrace(frames, 40), 2);
    std::_Exit(70);
}

// For functions disabled.txt marks "report". The first argument is often a type hash.
extern "C" int harness_report(const char* name, unsigned long argument) {
    std::fprintf(stderr, "harness: %s first argument %#lx\n", name, argument);
    return 0;
}
