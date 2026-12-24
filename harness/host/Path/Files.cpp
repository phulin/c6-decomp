#include <cstddef>
#include <cwchar>

namespace Platform {
const wchar_t* wcsrchr(const wchar_t* text, wchar_t character);
int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source);
} // namespace Platform

namespace Path {

static inline std::size_t CharacterCount(const wchar_t* text) {
    return text ? std::wcslen(text) : 0;
}

// Linux Civ6 VA 0x39ac623
int ReverseFindDelimiter(const wchar_t* path) {
    int index = -1;
    if (path) {
        const int length = static_cast<int>(CharacterCount(path));
        if (length) {
            index = length - 1;
            const wchar_t* at = path + index;
            bool found = false;
            do {
                found = *at == L'/' || *at == L'\\';
                if (!found) {
                    --index;
                    --at;
                }
            } while (!found && index >= 0);
        }
    }
    return index;
}

// Linux Civ6 VA 0x39ac74b
int GetFileExtension(const wchar_t* path, wchar_t* extension, std::size_t size) {
    int length = -1;
    const wchar_t* dot = Platform::wcsrchr(path, L'.');
    const int index = dot ? static_cast<int>(dot - path) : -1;
    if (index != -1 && ReverseFindDelimiter(path) < index) {
        length = static_cast<int>(CharacterCount(path)) - index;
        if (extension && static_cast<unsigned>(length + 1) <= size) {
            const wchar_t* source = path + index;
            Platform::wcscpy_s(extension, static_cast<unsigned>(size), source);
        }
    }
    return length;
}

} // namespace Path
