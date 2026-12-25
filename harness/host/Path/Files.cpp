#include <cstddef>
#include <cwchar>

namespace Platform {
const wchar_t* wcsrchr(const wchar_t* text, wchar_t character);
int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source);
int wcsncpy_s(wchar_t* destination, std::size_t size, const wchar_t* source, std::size_t count);
wchar_t* wcscpy(wchar_t* destination, const wchar_t* source);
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

// Linux Civ6 VA 0x39ac58f
int FindDriveName(const wchar_t* path) {
    if (path) {
        if ((path[0] == L'/' && path[1] == L'/') || (path[0] == L'\\' && path[1] == L'\\')) {
            unsigned index = 2;
            while (const wchar_t character = path[index]) {
                const bool found = character == L'/' || character == L'\\';
                index += !found;
                if (found) break;
            }
            return index;
        }
        int index = 0;
        do {
            const wchar_t character = path[index];
            if (!character || character == L'/' || character == L'\\') break;
            ++index;
            if (character == L':') return index;
        } while (true);
    }
    return -1;
}

// Linux Civ6 VA 0x39ac7e3
int GetFileName(const wchar_t* path, wchar_t* name, std::size_t size) {
    int length;
    int start = ReverseFindDelimiter(path);
    if (start != -1) { ++start; length = static_cast<int>(CharacterCount(path)) - start; if (name && static_cast<unsigned>(length + 1) <= size) { const wchar_t* source = path + start; Platform::wcscpy_s(name, static_cast<unsigned>(size), source); } } else { start = FindDriveName(path); if (start != -1) { length = static_cast<int>(CharacterCount(path)) - start; if (name && static_cast<unsigned>(length + 1) <= size) { const wchar_t* source = path + start; Platform::wcscpy_s(name, static_cast<unsigned>(size), source); } } else { length = static_cast<int>(CharacterCount(path)); if (name && static_cast<unsigned>(length + 1) <= size) Platform::wcscpy_s(name, static_cast<unsigned>(size), path); } }
    return length;
}

// Linux Civ6 VA 0x39ac887
int GetFilePath(const wchar_t* path, wchar_t* directory, std::size_t size) {
    int length = ReverseFindDelimiter(path);
    if (length != -1) {
        ++length;
        if (directory && static_cast<unsigned>(length + 1) <= size) {
            const std::size_t count = length;
            Platform::wcsncpy_s(directory, static_cast<unsigned>(size), path, count);
            directory[count + 1] = 0;
        }
    } else if (FindDriveName(path) == -1) {
        length = static_cast<int>(CharacterCount(path));
        if (directory && static_cast<unsigned>(length + 1) <= size) Platform::wcscpy_s(directory, static_cast<unsigned>(size), path);
    }
    return length;
}

// Linux Civ6 VA 0x39ac927
int GetFileTitle(const wchar_t* path, wchar_t* title, std::size_t size) {
    int length = GetFileName(path, title, size);
    if (title && static_cast<unsigned>(length + 1) <= size) {
        const wchar_t* dot = Platform::wcsrchr(title, L'.');
        const int index = dot ? static_cast<int>(dot - title) : -1;
        if (index >= 0) {
            title[index] = 0;
            length = index;
        }
    } else {
        const wchar_t* dot = Platform::wcsrchr(path, L'.');
        const int index = dot ? static_cast<int>(dot - path) : -1;
        if (index >= 0) length -= static_cast<int>(CharacterCount(path)) - index;
    }
    return length;
}

static inline bool IsDelimiter(wchar_t character) { return character == L'\\' || character == L'/'; }

// Linux Civ6 VA 0x39ac9ca
unsigned Concat(const wchar_t* left, const wchar_t* right, wchar_t* path, std::size_t size) {
    const unsigned leftLength = static_cast<unsigned>(CharacterCount(left));
    const unsigned rightLength = static_cast<unsigned>(CharacterCount(right));
    unsigned length;
    if (leftLength) {
        if (IsDelimiter(left[leftLength - 1])) {
            if (rightLength) {
                const wchar_t first = right[0];
                length = leftLength + rightLength;
                if (IsDelimiter(first)) {
                    --length;
                    if (length + 1 <= size) {
                        Platform::wcscpy(path, left);
                        Platform::wcscpy(path + leftLength, right + 1);
                    }
                } else if (length + 1 <= size) {
                    Platform::wcscpy(path, left);
                    Platform::wcscpy(path + leftLength, right);
                }
            } else {
                length = leftLength;
                if (length + 1 <= size) Platform::wcscpy(path, left);
            }
        } else if (rightLength) {
            const wchar_t first = right[0];
            length = leftLength + rightLength;
            if (IsDelimiter(first)) {
                if (length + 1 <= size) {
                    Platform::wcscpy(path, left);
                    Platform::wcscpy(path + leftLength, right);
                }
            } else {
                ++length;
                if (length + 1 <= size) {
                    Platform::wcscpy(path, left);
                    path[leftLength] = L'/';
                    Platform::wcscpy(path + leftLength + 1, right);
                }
            }
        } else {
            length = leftLength;
            if (length + 1 <= size) Platform::wcscpy(path, left);
        }
    } else {
        length = rightLength;
        if (length + 1 <= size) Platform::wcscpy(path, right);
    }
    return length;
}

} // namespace Path
