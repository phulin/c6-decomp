#ifdef _WIN32
#include <EASTL/allocator.h>
#include <malloc.h>
#include <new>

#if !EASTL_DLL
// EASTL uses the same deallocator for both new[] overloads. Keep them on
// the aligned CRT heap, including the default 16-byte XP2 allocation.
void* operator new[](size_t bytes, size_t alignment, size_t offset,
                     const char*, int, unsigned, const char*, int) {
    if (bytes > static_cast<size_t>(-1) - 15) throw std::bad_alloc();
    const size_t capacity = bytes ? (bytes + 15) & ~size_t(15) : 16;
    if (alignment < 16) alignment = 16;
    void* memory = _aligned_offset_malloc(capacity, alignment, offset);
    if (!memory) throw std::bad_alloc();
    return memory;
}

void* operator new[](size_t bytes, const char* name, int flags, unsigned debug,
                     const char* file, int line) {
    return ::operator new[](bytes, 16, 0, name, flags, debug, file, line);
}
#endif

void eastl::allocator::deallocate(void* memory, size_t) {
#if EASTL_DLL
    if (memory) delete[] static_cast<char*>(static_cast<void**>(memory)[-1]);
#else
    _aligned_free(memory);
#endif
}
#endif
