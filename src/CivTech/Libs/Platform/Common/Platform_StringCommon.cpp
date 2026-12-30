#include "CivTech/Libs/Platform/Common/Platform_String.h"

// Linux imports these helpers from the Civ6 executable.
#ifdef _MSC_VER
#include <cerrno>
#include <locale>

namespace Platform::Details {

template<class T>
std::size_t impl_strlen(const T* s) {
    std::size_t length = 0;
    while (*s) {
        ++length;
        ++s;
    }
    return length;
}

template<class T>
int impl_strcmp(const T* a, const T* b) {
    do {
        if (*a != *b) return *a > *b ? 1 : -1;
        ++a;
    } while (*b++);
    return 0;
}

template<class T>
T* impl_strcpy(T* dest, const T* source) {
    std::size_t count = impl_strlen(source) + 1;
    if (source < dest && dest < source + count) {
        T* out = dest + count;
        source += count;
        while (count--) *--out = *--source;
    } else {
        T* out = dest;
        while (count--) *out++ = *source++;
    }
    return dest;
}

template<class T>
int impl_strcpy_s(T* dest, std::size_t size, const T* source) {
    if (!dest || !source || !size) return errno = EINVAL;
    T* out = dest;
    while (*source && --size) *out++ = *source++;
    if (!size) {
        *dest = 0;
        return errno = ERANGE;
    }
    *out = 0;
    return 0;
}

template<class T>
int impl_strncpy_s(T* dest, std::size_t size, const T* source, std::size_t count) {
    if (!count) {
        if (!dest && !size) return 0;
        if (!dest || !size) return errno = EINVAL;
        *dest = 0;
        return 0;
    }
    if (!dest || !source || !size) return errno = EINVAL;
    T* out = dest;
    int result = 0;
    if (count == _TRUNCATE) {
        while (*source && --size) *out++ = *source++;
        if (!size) result = STRUNCATE;
    } else {
        while (*source && count-- && --size) *out++ = *source++;
        if (!size) {
            *dest = 0;
            return errno = ERANGE;
        }
    }
    *out = 0;
    return result;
}

template<class T>
const T* impl_strrchr(const T* s, T value) {
    const T* last = nullptr;
    while (*s) {
        if (*s == value) last = s;
        ++s;
    }
    return last;
}

template<class T>
T impl_tolower(T value) {
    return std::tolower(value, std::locale());
}

template<class T>
int impl_stricmp(const T* a, const T* b) {
    do {
        if (impl_tolower(*a) != impl_tolower(*b))
            return impl_tolower(*a) > impl_tolower(*b) ? 1 : -1;
        ++a;
    } while (*b++);
    return 0;
}

template char16_t impl_tolower(char16_t);
template int impl_stricmp(const char16_t*, const char16_t*);
template std::size_t impl_strlen(const char16_t*);
template int impl_strcmp(const char16_t*, const char16_t*);
template char16_t* impl_strcpy(char16_t*, const char16_t*);
template int impl_strcpy_s(char16_t*, std::size_t, const char16_t*);
template int impl_strncpy_s(char16_t*, std::size_t, const char16_t*, std::size_t);
template const char16_t* impl_strrchr(const char16_t*, char16_t);

} // namespace Platform::Details
#endif
