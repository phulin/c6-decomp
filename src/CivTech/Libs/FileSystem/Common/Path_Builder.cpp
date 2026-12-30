#include "CivTech/Libs/FileSystem/Common/Path_Builder.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"

namespace Path {
namespace {
using namespace Platform::Details;

template<class T>
std::size_t Length(const T* path) {
    return path ? impl_strlen(path) : 0;
}

template<class T>
bool Separator(T c) { return c == u'/' || c == u'\\'; }

template<class T>
int ReverseFindDelimiter(const T* path) {
    int index = Length(path);
    if (index) {
        --index;
        std::ptrdiff_t at = index;
        do {
            if (Separator(path[at])) break;
            --at;
        } while (--index >= 0);
        return index;
    }
    return -1;
}

template<class T>
__forceinline int FindDriveName(const T* path) {
    if (!path) return -1;
    if ((path[0] == u'/' && path[1] == u'/') || (path[0] == u'\\' && path[1] == u'\\')) {
        int i = 2;
        const auto* p = path + 2;
        while (*p && !Separator(*p)) { ++i; ++p; }
        return i;
    }
    int i = 0;
    if (*path) {
        const auto* p = path;
        while (T c = *p) {
            if (Separator(c)) break;
            ++i;
            ++p;
            if (c == u':') return i;
        }
    }
    return -1;
}

template<class T>
int LastDot(const T* path) {
    const auto* dot = impl_strrchr(path, T('.'));
    return dot ? static_cast<int>(dot - path) : -1;
}

template<class T>
__forceinline int CopyFrom(const T* path, int start, T* out, std::size_t capacity) {
    const unsigned int length = Length(path) - start;
    if (out && capacity >= length + 1) impl_strcpy_s(out, capacity, path + start);
    return length;
}

template<class T>
__forceinline int GetFileExtensionImpl(const T* path, T* out, std::size_t capacity) {
    const int dot = LastDot(path);
    if (dot == -1 || ReverseFindDelimiter(path) >= dot) return -1;
    return CopyFrom(path, dot, out, capacity);
}

template<class T>
__forceinline int GetFileNameImpl(const T* path, T* out, std::size_t capacity) {
    const int delimiter = ReverseFindDelimiter(path);
    if (delimiter != -1) return CopyFrom(path, delimiter + 1, out, capacity);
    const int drive = FindDriveName(path);
    if (drive != -1) return CopyFrom(path, drive, out, capacity);
    return CopyFrom(path, 0, out, capacity);
}

template<class T>
__forceinline int GetFilePathImpl(const T* path, T* out, std::size_t capacity) {
    const int delimiter = ReverseFindDelimiter(path);
    if (delimiter != -1) {
        const int count = delimiter + 1;
        if (out && capacity >= static_cast<unsigned int>(count) + 1) {
            impl_strncpy_s(out, capacity, path, count);
            (out + count)[1] = 0;
        }
        return count;
    }
    if (FindDriveName(path) != -1) return -1;
    return CopyFrom(path, 0, out, capacity);
}

template<class T>
int StripExtension(T* out, int length) {
    const int dot = LastDot(out);
    if (dot < 0) return length;
    out[dot] = 0;
    return dot;
}

template<class T>
__forceinline unsigned int ConcatImpl(const T* left, const T* right, T* out, std::size_t capacity) {
    const unsigned int a = Length(left);
    const unsigned int b = Length(right);
    if (a != 0) {
        if (Separator(left[a - 1])) {
            if (b) {
                if (Separator(*right)) {
                    const unsigned int length = a + b - 1;
                    if (capacity >= length + 1) {
                        impl_strcpy(out, left);
                        impl_strcpy(out + a, right + 1);
                    }
                    return length;
                }
                if (capacity >= a + b + 1) {
                    impl_strcpy(out, left);
                    impl_strcpy(out + a, right);
                }
                return a + b;
            }
        } else if (b) {
            if (Separator(*right)) {
                if (capacity >= a + b + 1) {
                    impl_strcpy(out, left);
                    impl_strcpy(out + a, right);
                }
                return a + b;
            }
            const unsigned int length = a + b + 1;
            if (capacity >= length + 1) {
                impl_strcpy(out, left);
                auto* tail = &out[a];
                *tail = u'/';
                impl_strcpy(tail + 1, right);
            }
            return length;
        }
        if (capacity >= a + 1) impl_strcpy(out, left);
        return a;
    }
    if (capacity >= b + 1) impl_strcpy(out, right);
    return b;
}
} // namespace

// Windows XP2 RVA 0x997840
int GetFileExtension(const char16_t* path, char16_t* out, std::size_t capacity) {
    return GetFileExtensionImpl(path, out, capacity);
}

// Windows XP2 RVA 0x997920
int GetFileName(const char16_t* path, char16_t* out, std::size_t capacity) {
    return GetFileNameImpl(path, out, capacity);
}

// Windows XP2 RVA 0x997ab0
int GetFilePath(const char16_t* path, char16_t* out, std::size_t capacity) {
    return GetFilePathImpl(path, out, capacity);
}

// Windows XP2 RVA 0x997c10
int GetFileTitle(const char16_t* path, char16_t* out, std::size_t capacity) {
    int length = Path::GetFileName(path, out, capacity);
    if (out && capacity >= static_cast<unsigned int>(length) + 1) {
        return StripExtension(out, length);
    } else {
        const int dot = LastDot(path);
        if (dot >= 0) length -= Length(path) - dot;
    }
    return length;
}

// Windows XP2 RVA 0x9976f0
unsigned int Concat(const char16_t* left, const char16_t* right, char16_t* out, std::size_t capacity) {
    return ConcatImpl(left, right, out, capacity);
}

// Linux Civ6 VA 0x39ac74b
int GetFileExtension(const wchar_t* path, wchar_t* out, std::size_t capacity) {
    return GetFileExtensionImpl(path, out, capacity);
}

// Linux Civ6 VA 0x39ac7e3
int GetFileName(const wchar_t* path, wchar_t* out, std::size_t capacity) {
    return GetFileNameImpl(path, out, capacity);
}

// Linux Civ6 VA 0x39ac887
int GetFilePath(const wchar_t* path, wchar_t* out, std::size_t capacity) {
    return GetFilePathImpl(path, out, capacity);
}

// Linux Civ6 VA 0x39ac927
int GetFileTitle(const wchar_t* path, wchar_t* out, std::size_t capacity) {
    int length = Path::GetFileName(path, out, capacity);
    if (out && capacity >= static_cast<unsigned int>(length) + 1) {
        return StripExtension(out, length);
    } else {
        const int dot = LastDot(path);
        if (dot >= 0) length -= Length(path) - dot;
    }
    return length;
}

// Linux Civ6 VA 0x39ac9ca
unsigned int Concat(const wchar_t* left, const wchar_t* right, wchar_t* out, std::size_t capacity) {
    return ConcatImpl(left, right, out, capacity);
}

} // namespace Path
