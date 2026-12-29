#include <cwchar>

namespace Path {
namespace {
bool Separator(wchar_t c) { return c == L'/' || c == L'\\'; }

const wchar_t* Filename(const wchar_t* path) {
    const wchar_t* start = path;
    for (const wchar_t* p = path; *p; ++p) {
        if (Separator(*p) || (start == path && *p == L':')) start = p + 1;
    }
    return start;
}

void Copy(const wchar_t* start, size_t length, wchar_t* out, size_t capacity) {
    if (out && length < capacity) {
        std::wmemmove(out, start, length);
        out[length] = 0;
    }
}
}

// Linux Civ6 VA 0x39ac74b
void GetFileExtension(const wchar_t* path, wchar_t* out, size_t capacity) {
    const auto dot = std::wcsrchr(Filename(path), L'.');
    if (dot) Copy(dot, std::wcslen(dot), out, capacity);
}

// Linux Civ6 VA 0x39ac7e3
void GetFileName(const wchar_t* path, wchar_t* out, size_t capacity) {
    const auto start = Filename(path);
    Copy(start, std::wcslen(start), out, capacity);
}

// Linux Civ6 VA 0x39ac887
void GetFilePath(const wchar_t* path, wchar_t* out, size_t capacity) {
    const auto start = Filename(path);
    if (start == path) Copy(path, std::wcslen(path), out, capacity);
    else if (Separator(start[-1])) Copy(path, start - path, out, capacity);
}

// Linux Civ6 VA 0x39ac927
void GetFileTitle(const wchar_t* path, wchar_t* out, size_t capacity) {
    const auto start = Filename(path);
    const auto dot = std::wcsrchr(start, L'.');
    if (std::wcslen(start) < capacity)
        Copy(start, dot ? dot - start : std::wcslen(start), out, capacity);
}

// Linux Civ6 VA 0x39ac9ca
void Concat(const wchar_t* left, const wchar_t* right, wchar_t* out, size_t capacity) {
    size_t length = left ? std::wcslen(left) : 0;
    if (!right) right = L"";
    const bool ends = length && Separator(left[length - 1]);
    const bool starts = Separator(*right);
    if (ends && starts) ++right;
    const bool insert = length && *right && !ends && !starts;
    const auto tail = std::wcslen(right);
    if (!out || length + insert + tail >= capacity) return;
    if (length) std::wmemmove(out, left, length);
    if (insert) out[length++] = L'\\';
    Copy(right, tail, out + length, capacity - length);
}

} // namespace Path
